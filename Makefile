### This file heavily references ds-pokemon-hacking/White2Upgrade
### A huge thank you to the contributors of ds-pokemon-hacking
### for all of their hard work over the years!

# Project specific
project     := SUIT5
rom_code    := IRDO

# Directory configuration
build_dir   := build
incl_dir    := include
ext_dir     := externals

romfs       := $(build_dir)/romfs
build_fs    := $(romfs)/data

src_dir     := src
lib_dir     := libs
data_dir    := data
pmc_dir     := pmc
patches_dir := $(build_fs)/patches
romlibs_dir := $(build_fs)/suit5

# Targets
## Code
srcs    := $(wildcard $(src_dir)/*.cpp)
objs    := $(addprefix $(build_dir)/src/, $(notdir $(srcs:.cpp=.o)))
headers := $(wildcard $(src_dir)/*.hpp) $(wildcard $(lib_dir)/*.hpp)
libsrcs := $(wildcard $(lib_dir)/*.cpp)
libobjs := $(addprefix $(build_dir)/libs/, $(notdir $(libsrcs:.cpp=.o)))
libelfs := $(libobjs:.o=.elf)
libdlls := $(addprefix $(romlibs_dir)/, $(notdir $(libobjs:.o=.dll)))
esdb    := $(pmc_dir)/$(rom_code).yml
ExtLib_dep := $(build_dir)/ExtLib.Heap.a $(build_dir)/ExtLib.IO.a $(build_dir)/ExtLib.ABI.a $(build_dir)/ExtLib.Base.a

# Tools
as            := arm-none-eabi-as
gcc           := arm-none-eabi-gcc
ld            := arm-none-eabi-ld
ar            := arm-none-eabi-ar
python        := python3
CTRMap        := tools/CTRMap.jar
ESDBTrim      := tools/ESDBTrimmer.py

# Flags
c_flags       := -mthumb -march=armv5t -mthumb-interwork -r -w -fno-rtti -fno-exceptions
as_flags      := -mthumb -march=armv5t -mthumb-interwork -r -W -x assembler-with-cpp
include_flags := -I$(incl_dir) -I$(ext_dir) -I$(ext_dir)/swan -I$(ext_dir)/ExtLib -I$(ext_dir)/libRPM/include
ld_flags      := --start-group $(ExtLib_dep) --end-group

# Python
venv := $(build_dir)/venv
reqs := pyyaml

# Add our includes
c_flags += $(include_flags)

# Defines
defines ?=
ifneq ($(defines),)
	c_flags += $(addprefix -D,$(defines))
endif

vpath %.cpp $(src_dir) $(lib_dir)

# -------------------------------------------------------------------
# Targets 
# -------------------------------------------------------------------
# Default
all: code

# Code
code: $(patches_dir)/$(project).dll libraries
libraries: $(libdlls)

# Define reusable methods
define make_dll
	@ mkdir -p $(@D)
	@ echo "[>] Creating DLL $@..."
	@ java -cp $(CTRMap) rpm.cli.RPMTool -i $< --fourcc DLXF -o $@ --esdb $(esdb) --generate-relocations > /dev/null
endef

define link_elf
	@ mkdir -p $(@D)
	@ echo "[+] Linking all objects into $@..."
	@ $(ld) $(ld_flags) -o $@ -r $^
endef

define compile_cpp
	@ echo "[+] Compiling $<..."
	@ mkdir -p $(@D)
	@ $(gcc) $(c_flags) -c $< -o $@
endef

# Include the Makefiles for ExtLib
include $(ext_dir)/ExtLib.mk

# Make the DLLs
$(patches_dir)/%.dll: $(build_dir)/src/%.elf
	$(make_dll)
$(romlibs_dir)/%.dll: $(build_dir)/libs/%.elf
	$(make_dll)

# Link the objects into ELFs
.PRECIOUS: $(build_dir)/src/%.elf $(build_dir)/libs/%.elf
$(build_dir)/src/%.elf: $(objs) $(ExtLib_dep)
	$(link_elf)
$(build_dir)/libs/%.elf: $(libobjs)
	$(link_elf)


# -------------------------------------------------------------------
# Prerequisites 
# -------------------------------------------------------------------
# All code compilation rules
$(build_dir)/src/%.o: $(src_dir)/%.cpp $(headers)
	$(compile_cpp)
$(build_dir)/libs/%.o: $(lib_dir)/%.cpp $(headers)
	$(compile_cpp)

# Misc. tools
$(venv):
	@ echo "[#] Creating Python virtual environment..."
	@ $(python) -m venv $(venv)
	@ echo "[^] Installing requirements..."
	@ source "$(venv)/bin/activate"; \
	  $(python) -m pip install $(reqs) > /dev/null

# Include the Makefile for our ESDB's rules
include $(pmc_dir)/Makefile.mk

# Clean the working directory
clean:
	rm -rf $(build_dir)/*.* $(build_dir)/src $(build_dir)/libs $(ExtLib_build) $(Print_build) $(romfs)

# Purge it completely (venv included)
purge:
	rm -rf $(build_dir)

.PHONY: all code esdb clean purge
