# A huge thank you to HelloOO7 for their PMC and its PrintService!

Print_src   := $(ext_dir)/PMC/PrintService/PrintService
Print_build := $(build_dir)/PrintService

Print_srcs := $(wildcard $(Print_src)/*.cpp)
Print_objs := $(addprefix $(Print_build)/, $(notdir $(Print_srcs:.cpp=.o)))

Print_dll := $(patches_dir)/PrintService.dll
Print_elf := $(build_dir)/PrintService.elf

print_service: $(Print_dll)

$(Print_dll): $(Print_elf)
	$(make_dll)

$(Print_elf): $(Print_objs)
	$(link_elf)

$(Print_build)/%.o: $(Print_src)/%.cpp # $(compile_cpp)
	@ echo "[*] Compiling PMC/PrintService $@..."
	@ mkdir -p $(@D)
	@ $(gcc) $(c_flags) -c $< -o $@
