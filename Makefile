BUILD_DIR ?= build-debug
CMAKE ?= cmake
GDB ?= gdb

.PHONY: debug debug-config gdb

debug-config:
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG="-g -O0 -fopenmp" -DCMAKE_EXE_LINKER_FLAGS="-fopenmp"

debug: debug-config
	$(CMAKE) --build $(BUILD_DIR) -j

gdb: debug
	$(GDB) --args $(BUILD_DIR)/front_line_game