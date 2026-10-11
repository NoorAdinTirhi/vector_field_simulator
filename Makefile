BUILD_DIR ?= build-debug
SANITIZE_BUILD_DIR ?= build-sanitize
CMAKE ?= cmake
GDB ?= gdb

.PHONY: debug debug-config sanitize sanitize-config gdb

debug-config:
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG="-g -O0 -fopenmp" -DCMAKE_EXE_LINKER_FLAGS="-fopenmp"

debug: debug-config
	$(CMAKE) --build $(BUILD_DIR) -j

sanitize-config:
	$(CMAKE) -S . -B $(SANITIZE_BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG="-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -fopenmp" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined -fopenmp"

sanitize: sanitize-config
	$(CMAKE) --build $(SANITIZE_BUILD_DIR) -j

gdb: debug
	$(GDB) --args $(BUILD_DIR)/front_line_game