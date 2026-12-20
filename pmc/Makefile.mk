### Thank you to ds-pokemon-hacking/ESDB-Tools!

.PHONY: FORCE

esdb: $(elfs) $(pmc_dir)/$(rom_code).yml

# Misc. vars
ext_esdb := $(wildcard $(incl_dir)/*.yml)
elfs     := $(build_dir)/src/$(project).elf $(libelfs)

# -------------------------------------------------------------------
# Rules
# -------------------------------------------------------------------
# ESDBs
## Trims and outputs the final ESDB
$(pmc_dir)/%.yml: $(ext_dir)/swan/%.yml FORCE $(venv) $(ext_esdb) $(elfs)
	@ echo "[-] Trimming the final ESDB..."
	@ source "$(venv)/bin/activate"; \
	  $(python) $(ESDBTrim) -i $< $(addprefix -i , $(ext_esdb)) -o $@ $(addprefix -s , $(elfs))
