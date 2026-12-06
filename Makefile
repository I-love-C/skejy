DEPLOY_DIR = deploy
LINUX_BUILD_DIR = build/linux
WINDOWS_BUILD_DIR = build/windows

WINDOWS_TOOLCHAIN=../../windows-toolchain.cmake
DOCKER_IMAGE_NAME=skejy-builder-source

APP_NAME = skejy

.PHONY: all linux windows clean docker test
all: linux windows docker

run_linux: linux
	$(DEPLOY_DIR)/$(APP_NAME)_linux

docker:
	docker build -t $(DOCKER_IMAGE_NAME) .
	@docker create --name extractor $(DOCKER_IMAGE_NAME):latest
	docker cp extractor:/app/deploy/skejy_linux ./$(DEPLOY_DIR)/$(APP_NAME)_docker_build
	@docker rm extractor
	@echo "Docker build (linux) at ./$(DEPLOY_DIR)/$(APP_NAME)_docker_build"

$(LINUX_BUILD_DIR)/CMakeCache.txt:
	cmake -B $(LINUX_BUILD_DIR) -S .

$(WINDOWS_BUILD_DIR)/CMakeCache.txt:
	cmake -B $(WINDOWS_BUILD_DIR) -S . -DCMAKE_TOOLCHAIN_FILE=$(WINDOWS_TOOLCHAIN)

# warning when using -j $(shell nproc) on cmake line
# gmake[4]: warning: jobserver unavailable: using -j1.  Add '+' to parent make rule.
# not important but something to keep an eye on
test: $(LINUX_BUILD_DIR)/CMakeCache.txt
	@cmake --build $(LINUX_BUILD_DIR) > /dev/null
	@cd $(LINUX_BUILD_DIR) && ctest --output-on-failure -j $(shell nproc)

linux: $(LINUX_BUILD_DIR)/CMakeCache.txt
	@mkdir -p $(DEPLOY_DIR)
	cmake --build $(LINUX_BUILD_DIR) -j $(shell nproc)
	@cp $(LINUX_BUILD_DIR)/src/$(APP_NAME) $(DEPLOY_DIR)/$(APP_NAME)_linux
	@echo "Linux build at ./$(DEPLOY_DIR)/$(APP_NAME)_linux"

windows: $(WINDOWS_BUILD_DIR)/CMakeCache.txt
	@mkdir -p $(DEPLOY_DIR)
	cmake --build $(WINDOWS_BUILD_DIR) -j $(shell nproc)
	@cp $(WINDOWS_BUILD_DIR)/src/$(APP_NAME).exe $(DEPLOY_DIR)/$(APP_NAME)_windows.exe
	@echo "Windows build ready in $(DEPLOY_DIR)/"

clean:
	rm -rf $(LINUX_BUILD_DIR) $(WINDOWS_BUILD_DIR) $(DEPLOY_DIR)
