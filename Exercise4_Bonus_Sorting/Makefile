# Makefile: Exercise 4, Tim, Shell and Bucket Sort. Generated from docs/makefile_guide.md.
# Requires GNU Make 3.81+. Override the compiler with: make CXX=clang++

CXXSTD    := -std=c++17
WARNINGS  := -Wall -Wextra -Wpedantic -Wshadow -Wconversion
CXXFLAGS  ?= -O2 -g
CPPFLAGS  += -Iinclude
LDFLAGS   ?=

BUILD_DIR ?= build
BIN_DIR   ?= bin

LIB_SRCS  := src/bonus_sorting.cpp
DEMO_SRCS := src/main.cpp
TEST_SRCS := tests/test_bonus_sorting.cpp

LIB_OBJS  := $(LIB_SRCS:%.cpp=$(BUILD_DIR)/%.o)
DEMO_OBJS := $(DEMO_SRCS:%.cpp=$(BUILD_DIR)/%.o)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD_DIR)/%.o)
DEPS      := $(LIB_OBJS:.o=.d) $(DEMO_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

DEMO      := $(BIN_DIR)/bonus_sort_demo
TESTS     := $(BIN_DIR)/bonus_sort_tests

SANITIZE_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all

.PHONY: all demo tests test run sanitize clean help

all: $(DEMO) $(TESTS)

demo: $(DEMO)

tests: $(TESTS)

test: $(TESTS)
	./$(TESTS)

run: $(DEMO)
	./$(DEMO) $(ARGS)

sanitize:
	$(MAKE) BUILD_DIR=build/sanitize BIN_DIR=bin/sanitize \
		CXXFLAGS="-O1 -g $(SANITIZE_FLAGS)" LDFLAGS="$(SANITIZE_FLAGS)" test

$(DEMO): $(LIB_OBJS) $(DEMO_OBJS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ -o $@

$(TESTS): $(LIB_OBJS) $(TEST_OBJS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXSTD) $(WARNINGS) $(CXXFLAGS) $(CPPFLAGS) -Itests -MMD -MP -c $< -o $@

clean:
	rm -rf build bin

help:
	@echo "Targets: all (default), demo, tests, test, run ARGS=\"...\", sanitize, clean"

-include $(DEPS)
