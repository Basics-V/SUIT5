# ExtLib is a necessary library
# Based on NitroKernel's CMakeLists.txt
# A huge thank you to HelloOO7 for their NitroKernel and ExtLib!

ExtLib_src   := $(ext_dir)/ExtLib
ExtLib_build := $(build_dir)/ExtLib

Heap_cpp_srcs := $(wildcard $(ExtLib_src)/Heap/*.cpp)
IO_cpp_srcs := $(wildcard $(ExtLib_src)/IO/*.cpp)
ABI_cpp_srcs := $(wildcard $(ExtLib_src)/ABI/*.cpp)
ABI_asm_srcs := $(wildcard $(ExtLib_src)/ABI/*.s)
Base_cpp_srcs := $(wildcard $(ExtLib_src)/Util/*.cpp)

Heap_objs := $(addprefix $(ExtLib_build)/, $(notdir $(Heap_cpp_srcs:.cpp=.o)))
IO_objs   := $(addprefix $(ExtLib_build)/, $(notdir $(IO_cpp_srcs:.cpp=.o)))
ABI_objs  := $(addprefix $(ExtLib_build)/, $(notdir $(ABI_cpp_srcs:.cpp=.o) $(notdir $(ABI_asm_srcs:.s=.o))))
Base_objs := $(addprefix $(ExtLib_build)/, $(notdir $(Base_cpp_srcs:.cpp=.o)))

vpath %.cpp $(ExtLib_src)/Heap $(ExtLib_src)/IO $(ExtLib_src)/ABI $(ExtLib_src)/Util
vpath %.s   $(ExtLib_src)/ABI

define make_archive
	@ echo "[&] Archiving $(notdir $@)..."
	@ mkdir -p $(@D)
	@ $(ar) rcs $@ $^
endef

$(build_dir)/ExtLib.Heap.a: $(Heap_objs)
	$(make_archive)
$(build_dir)/ExtLib.IO.a: $(IO_objs)
	$(make_archive)
$(build_dir)/ExtLib.ABI.a: $(ABI_objs)
	$(make_archive)
$(build_dir)/ExtLib.Base.a: $(Base_objs)
	$(make_archive)

$(ExtLib_build)/%.o: %.cpp
	@ echo "[*] Compiling ExtLib $@..."
	@ mkdir -p $(@D)
	@ $(gcc) $(c_flags) -DEXL_PLATFORM_GFL -c $< -o $@

$(ExtLib_build)/%.o: %.s
	@ echo "[*] Assembling ExtLib $@..."
	@ mkdir -p $(@D)
	@ $(gcc) $(as_flags) -DEXL_PLATFORM_GFL -c $< -o $@
