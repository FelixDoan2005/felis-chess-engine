# Shortcuts for the CMake presets in CMakePresets.json. Run from the cpp/ folder.
#   make                  build and run the tests (debug preset, g++)
#   make PRESET=release   any preset: debug, release, asan, tsan
#   make CXX=clang++      another compiler (run make distclean first when switching)
#   make check            format-check + test + lint, like CI
#   make clean            delete compiled files, keep the configuration
#   make distclean        delete the whole build folder
# MSVC doesn't use this file: cmake --preset msvc, cmake --build --preset msvc, ctest --preset msvc

PRESET ?= debug
BUILD_DIR := build/$(PRESET)
CLANG_FORMAT ?= clang-format
CLANG_TIDY ?= clang-tidy
SOURCES := $(wildcard include/felis/*.h src/*.cpp tests/*.cpp tests/*.h)
TIDY_SOURCES := $(wildcard src/*.cpp tests/*.cpp)

.PHONY: all configure build test run format format-check lint check clean distclean

all: test

configure:
	cmake --preset $(PRESET) -DCMAKE_CXX_COMPILER=$(CXX)

build: configure
	cmake --build --preset $(PRESET)

test: build
	ctest --preset $(PRESET)

run: build
	$(BUILD_DIR)/felis

format:
	$(CLANG_FORMAT) -i $(SOURCES)

format-check:
	$(CLANG_FORMAT) --dry-run --Werror $(SOURCES)

lint: configure
	$(CLANG_TIDY) -p $(BUILD_DIR) $(TIDY_SOURCES)

check: format-check test lint
	@echo all checks passed
	
# clean keeps the configuration (VS Code's IntelliSense reads it); distclean deletes everything
clean:
	cmake --build --preset $(PRESET) --target clean

distclean:
	cmake -E rm -rf build
