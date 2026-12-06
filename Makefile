DEPLOY_DIR = deploy
LINUX_BUILD_DIR = build/linux
WINDOWS_BUILD_DIR = build/windows

WINDOWS_TOOLCHAIN=../../windows-toolchain.cmake
DOCKER_IMAGE_NAME=skejy-builder-source

APP_NAME = skejy

.PHONY: all linux windows clean
all: linux windows docker

run_linux: linux
	$(DEPLOY_DIR)/$(APP_NAME)_linux

docker:
	docker build -t $(DOCKER_IMAGE_NAME) .
	@docker create --name extractor $(DOCKER_IMAGE_NAME):latest
	docker cp extractor:/app/deploy/skejy_linux ./$(DEPLOY_DIR)/$(APP_NAME)_docker_build
	@docker rm extractor
	@echo "Docker build (linux) at ./$(DEPLOY_DIR)/$(APP_NAME)_docker_build"

test: linux
	cd $(LINUX_BUILD_DIR) && ctest --output-on-failure

linux:
	@mkdir -p $(LINUX_BUILD_DIR)
	@mkdir -p $(DEPLOY_DIR)
	cd $(LINUX_BUILD_DIR) && cmake ../.. && make -j$(nproc)
	@cp $(LINUX_BUILD_DIR)/$(APP_NAME) $(DEPLOY_DIR)/$(APP_NAME)_linux
	@echo "Linux build at ./$(DEPLOY_DIR)/$(APP_NAME)_linux"

windows:
	@mkdir -p $(WINDOWS_BUILD_DIR)
	@mkdir -p $(DEPLOY_DIR)
	cd $(WINDOWS_BUILD_DIR) && cmake -DCMAKE_TOOLCHAIN_FILE=$(WINDOWS_TOOLCHAIN) ../.. && make  -j$(nproc)
	@cp $(WINDOWS_BUILD_DIR)/$(APP_NAME).exe $(DEPLOY_DIR)/$(APP_NAME)_windows.exe
	@echo "Windows build ready in $(DEPLOY_DIR)/"

clean:
	rm -rf $(LINUX_BUILD_DIR) $(WINDOWS_BUILD_DIR) $(DEPLOY_DIR)
