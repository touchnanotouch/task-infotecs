.PHONY: build build-linux build-windows run1 run2 run1-linux run2-linux run1-windows run2-windows clean

BUILD_DIR = build
CMAKE_EXEC = cmake

build-linux:
	@mkdir -p $(BUILD_DIR)/linux
	@cd $(BUILD_DIR)/linux && $(CMAKE_EXEC) -DBUILD_LINUX=ON ../.. && $(CMAKE_EXEC) --build .

build-windows:
	@mkdir -p $(BUILD_DIR)/windows
	@cd $(BUILD_DIR)/windows && $(CMAKE_EXEC) -DBUILD_WINDOWS=ON ../.. && $(CMAKE_EXEC) --build .

run1-linux: build-linux
	@./$(BUILD_DIR)/linux/program1

run2-linux: build-linux
	@./$(BUILD_DIR)/linux/program2

run1-windows: build-windows
	@./$(BUILD_DIR)/windows/program1.exe

run2-windows: build-windows
	@./$(BUILD_DIR)/windows/program2.exe

clean:
	@rm -rf $(BUILD_DIR)
