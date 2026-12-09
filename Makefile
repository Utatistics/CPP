
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -pthread
RELEASEFLAGS = -O2
DEBUGFLAGS = -g -O0
SANITIZERFLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

BUILD_DIR := build

# All sources
SRC := main.cpp $(wildcard test/*.cpp)

# Single test mode
TEST ?=
TEST_SRC := main.cpp test/test$(TEST).cpp

# Optional sanitizer mode
SANITIZE ?= 0

ifeq ($(SANITIZE),1)
    BUILD_FLAGS = $(DEBUGFLAGS) $(SANITIZERFLAGS)
else
    BUILD_FLAGS = $(RELEASEFLAGS)
endif

.PHONY: all build run debug clean

# Build everything
all:
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(BUILD_FLAGS) \
	$(SRC) \
	-o $(BUILD_DIR)/main

# Build either all or a specific test
build:
	@mkdir -p $(BUILD_DIR)
ifeq ($(TEST),)
	$(CXX) $(CXXFLAGS) $(BUILD_FLAGS) \
	$(SRC) \
	-o $(BUILD_DIR)/main
else
	$(CXX) $(CXXFLAGS) $(BUILD_FLAGS) \
	$(TEST_SRC) \
	-o $(BUILD_DIR)/$(shell echo $(TEST) | tr A-Z a-z)
endif

# Run either all or a specific test
run: build
ifeq ($(TEST),)
	@./$(BUILD_DIR)/main
else
	@./$(BUILD_DIR)/$(shell echo $(TEST) | tr A-Z a-z)
endif

# Build and launch GDB
debug:
	@mkdir -p $(BUILD_DIR)
ifeq ($(TEST),)
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) $(if $(filter 1,$(SANITIZE)),$(SANITIZERFLAGS)) \
	$(SRC) \
	-o $(BUILD_DIR)/main_dbg
	gdb -tui ./$(BUILD_DIR)/main_dbg
else
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) $(if $(filter 1,$(SANITIZE)),$(SANITIZERFLAGS)) \
	$(TEST_SRC) \
	-o $(BUILD_DIR)/$(shell echo $(TEST) | tr A-Z a-z)_dbg
	gdb -tui ./$(BUILD_DIR)/$(shell echo $(TEST) | tr A-Z a-z)_dbg
endif

# Clean build directory
clean:
	rm -rf $(BUILD_DIR)
