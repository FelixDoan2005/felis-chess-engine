# Shortcuts for the CMake presets in CMakePresets.json. Run from the cpp/ folder.
#   make                  build and run the tests (debug preset, g++)
#   make PRESET=release   any preset: debug, release, asan, tsan
#   make CXX=clang++      another compiler (run make clean first when switching)
#   make check            format-check + test + lint, like CI
# MSVC doesn't use this file: cmake --preset msvc, cmake --build --preset msvc, ctest --preset msvc

PRESET ?= debug
BUILD_DIR := build/$(PRESET)
CLANG_FORMAT ?= clang-format
CLANG_TIDY ?= clang-tidy
SOURCES := $(wildcard src/*.cpp src/*.h tests/*.cpp tests/*.h)
TIDY_SOURCES := $(wildcard src/*.cpp tests/*.cpp)

.PHONY: all configure build test run format format-check lint check clean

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

clean:
	cmake -E rm -rf build
