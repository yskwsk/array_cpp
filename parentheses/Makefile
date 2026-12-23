# SPDX-License-Identifier: Apache-2.0

CXX = g++

CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS = -Iinclude

# Directories
BUILD_DIR = build
TEST_DIR  = tests

# Files
TEST_SRC = $(TEST_DIR)/test_array.cpp
TEST_BIN = $(BUILD_DIR)/test_array
HEADERS  = $(wildcard include/array_cpp/*.hpp)

.PHONY: all test clean

all: $(TEST_BIN)

# Build the test executable
$(TEST_BIN): $(TEST_SRC) $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(TEST_SRC) -o $@

# Create the build directory
$(BUILD_DIR):
	mkdir -p $@

# Run tests
test: $(TEST_BIN)
	./$(TEST_BIN)

# Remove generated files
clean:
	rm -rf $(BUILD_DIR)
