DEPLOY_DIR = deploy
LINUX_BUILD_DIR = build/linux
WINDOWS_BUILD_DIR = build/windows

WINDOWS_TOOLCHAIN=../../windows-toolchain.cmake

APP_NAME = skejy

.PHONY: all linux windows clean
all: linux windows

run_linux: linux
	$(DEPLOY_DIR)/$(APP_NAME)_linux

linux:
	@mkdir -p $(LINUX_BUILD_DIR)
	@mkdir -p $(DEPLOY_DIR)
	cd $(LINUX_BUILD_DIR) && cmake ../.. && make
	@cp $(LINUX_BUILD_DIR)/$(APP_NAME) $(DEPLOY_DIR)/$(APP_NAME)_linux
	@echo "Linux build at ./$(DEPLOY_DIR)/$(APP_NAME)_linux"

windows:
	@mkdir -p $(WINDOWS_BUILD_DIR)
	@mkdir -p $(DEPLOY_DIR)
	cd $(WINDOWS_BUILD_DIR) && cmake -DCMAKE_TOOLCHAIN_FILE=$(WINDOWS_TOOLCHAIN) ../.. && make
	@cp $(WINDOWS_BUILD_DIR)/$(APP_NAME).exe $(DEPLOY_DIR)/$(APP_NAME)_windows.exe
	@echo "Windows build ready in $(DEPLOY_DIR)/"

clean:
	rm -rf $(LINUX_BUILD_DIR) $(WINDOWS_BUILD_DIR) $(DEPLOY_DIR)
