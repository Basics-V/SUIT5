from argparse import ArgumentParser
from pathlib import Path
from yaml import load, SafeLoader
from subprocess import run

final_matches = []

def sanitize(item):
    item = item.replace(
        "THUMB_BRANCH_LINK_", ""
    ).replace(
        "THUMB_BRANCH_SAFESTACK_", ""
    ).replace(
        "THUMB_BRANCH_", ""
    ).replace(
        "FULL_COPY_", ""
    ).replace(
        "ARM_BRANCH_LINK_", ""
    ).replace(
        "ARM_BRANCH_", ""
    )
    if item.split("_")[-1].startswith("0x"):
        item = "_".join(item.split("_")[:-1])
    if item not in final_matches:
        final_matches.append(item)

def parse_elf(file_path):
    entries = run(
        [ "arm-none-eabi-nm", file_path ],
        capture_output = True,
        check          = True,
        text           = True
    ).stdout
    for entry in entries.strip().split("\n"):
        entry = entry.strip().split()
        if len(entry) == 2:
            stype, symbol = entry
        elif len(entry) == 3:
            addr, stype, symbol = entry
        else:
            raise ValueError("unknown symbol entry:\n\t%s" % " ".join(entry))

        # Skip mangled symbols
        if symbol.startswith("_Z"):
            continue

        #print(stype, symbol)

        if stype in ("D", "U"):
            sanitize(symbol)

def parse_esdbs(esdb_paths, curate = True):
    esdb = {"Segments":[],"Symbols":[]}
    ext_syms = []
    for path in esdb_paths:
        with open(path, "r") as file:
            temp = load(file, Loader = SafeLoader)
            final = {"Segments":[],"Symbols":[]}
            extant_segs = 0
            seg_id_kv = {}
            # Sanitize segments
            for segment in temp["Segments"]:
                if segment["Type"] not in ("EXECUTABLE", "OVERLAY"):
                    if isinstance(segment["Name"], str) and segment["Name"][-4:] in ("_BSS", "DATA", "OREG"):
                        for symbol in temp["Symbols"]:
                            if symbol["Segment"] == segment["ID"]:
                                ext_syms.append({
                                    "Name": symbol["Name"],
                                    "Segment": segment["Name"],
                                    "Address": symbol["Address"]
                                })
                    continue
                seg_name = segment["Name"]
                try: seg_name = int(seg_name.lstrip("OVL_"))
                except: pass
                if segment["Type"] == "OVERLAY" and not isinstance(seg_name, int):
                    continue # Less relevant now?
                exists = False
                for segs in esdb["Segments"]:
                    if segs["Name"] == seg_name:
                        final["Segments"].append(
                            {
                                "Name": seg_name,
                                "Type": segment["Type"],
                                "ID": segs["ID"],
                            }
                        )
                        extant_segs += 1
                        exists = True
                        break
                if not exists:
                    final["Segments"].append(
                        {
                            "Name": seg_name,
                            "Type": segment["Type"],
                            "ID": len(final["Segments"]) + len(esdb["Segments"]) - extant_segs,
                        }
                    )
                seg_id_kv[segment["ID"]] = final["Segments"][-1]["ID"]
            
            # Sanitize symbols
            for symbol in temp["Symbols"]:
                # Symbol does not match with a useful segment
                new_seg = seg_id_kv.get(symbol["Segment"], None)
                if new_seg is None:
                    continue
                # Useless symbols
                if symbol["Name"][:4] in ("FUN_", "DAT_", "LAB_", "off_", "loc_", "sub_", "PTR_"):
                    continue
                if not isinstance(symbol["Address"], int):
                    raise ValueError("symbol %s has a non-int address" % symbol["Name"])
                exists = False
                for syms in esdb["Symbols"]:
                    break # Since this loop is currently useless
                    if syms["Address"] == symbol["Address"]:
                        if syms["Segment"] == new_seg:
                            #exists = True
                            break
                    if syms["Name"] == symbol["Name"]:
                        continue
                        print(syms, symbol)
                        raise Exception("This is likely an error symbol")
                if not exists:
                    final["Symbols"].append(
                        {
                            "Name": symbol["Name"],
                            "Segment": new_seg,
                            "Address": symbol["Address"],
                        }
                    )

            # Add all of the above to our final ESDB
            #esdb["Segments"] += final["Segments"]
            for fin_seg in final["Segments"]:
                found = False
                for seg in esdb["Segments"]:
                    if fin_seg["ID"] == seg["ID"]:
                        found = True
                        break
                if not found:
                    esdb["Segments"].append(fin_seg)
            esdb["Symbols"] += final["Symbols"]

    # Append extra symbols (_BSS, _DATA, etc.)
    for sym in ext_syms:
        for seg in esdb["Segments"]:
            if sym["Segment"].rstrip("_BSS").lstrip("OVL_") == str(seg["Name"]):
                esdb["Symbols"].append({
                    "Name": sym["Name"],
                    "Segment": seg["ID"],
                    "Address": sym["Address"]
                })
                break

    if not curate:
        return esdb

    segments = []
    out = {"Segments":[], "Symbols":[]}
    for symbol in esdb["Symbols"]:
        if symbol["Name"] in final_matches or symbol["Name"].startswith("__aeabi"):
            found = False
            for out_sym in out["Symbols"]:
                if out_sym["Name"] == symbol["Name"]:
                    found = True
                    break
            if not found:
                out["Symbols"].append(symbol)
                segments.append(symbol["Segment"])

    segments = set(segments)
    for segment in esdb["Segments"]:
        if segment["ID"] in segments:
            out["Segments"].append(segment)

    # Sort
    out["Segments"] = sorted(out["Segments"], key = lambda el: el["Name"] if isinstance(el["Name"], int) else -1)
    for n, el in enumerate(out["Segments"]):
        to_match = el["ID"]
        el["ID"] = n
        for symbol in out["Symbols"]:
            if symbol["Segment"] == to_match:
                symbol["updated_segment"] = n
    out["Symbols"] = sorted(out["Symbols"], key = lambda el: (el["updated_segment"], el["Address"]))

    return out

def output_yml(file_path, esdb):
    with open(file_path, "w") as file:
        file.write("Segments:\n")
        for segment in esdb["Segments"]:
            file.write("  - ID: 0x%X\n" % segment["ID"])
            file.write("    Name: %s\n" % segment["Name"])
            file.write("    Type: %s\n" % segment["Type"])
        
        file.write("\nSymbols:\n")
        for symbol in esdb["Symbols"]:
            file.write("  - Name: %s\n" % symbol["Name"])
            file.write("    Segment: 0x%X\n" % symbol.get("updated_segment", symbol["Segment"]))
            file.write("    Address: 0x%X\n" % symbol["Address"])

if __name__ == "__main__":
    parser = ArgumentParser(description = "Trims an ESDB file based on specified source files")

    parser.add_argument(
        "-i", "--input", 
        type = str,
        required = True,
        action = "append",
        help = "path to input ESDB(s) (.yml)"
    )
    parser.add_argument(
        "-o", "--output", 
        type = str,
        required = True,
        help = "path to output ESDB (.yml)"
    )
    parser.add_argument(
        "-s", "--source", 
        type = str,
        required = True,
        action = "append",
        help = "path to compiled binary(s) (.elf)"
    )

    args = parser.parse_args()

    # Read the source files
    for src in [ Path(src) for src in args.source ]:
        assert src.suffix == ".elf"
        parse_elf(src.resolve())

    # Read the ESDBs
    final_esdb = parse_esdbs([ Path(esdb) for esdb in args.input ])

    # Write the ESDB
    output_yml(args.output, final_esdb)
