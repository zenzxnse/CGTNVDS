# Makefile for cpp-dsa-from-scratch
#
# Each example is a standalone single-file C++23 program using only the standard
# library, compiled with one g++ invocation into ./bin, mirroring the src/
# subfolders (trees, graphs, backtracking, search).
#
# Tested with g++ 13.3 and -std=c++23.

CXX       ?= g++
CXXFLAGS  ?= -std=c++23 -O2 -Wall -Wextra
SRC_DIR   := src
BIN_DIR   := bin

# Find every source file under src/ (in any subfolder).
SOURCES := $(wildcard $(SRC_DIR)/*/*.cpp)
# Map src/<cat>/<name>.cpp -> bin/<cat>/<name>
BINARIES := $(patsubst $(SRC_DIR)/%.cpp,$(BIN_DIR)/%,$(SOURCES))

# Run order: a plain sort groups by category then name, which reads sensibly.
ORDER := $(sort $(BINARIES))

.PHONY: all run clean

all: $(BINARIES)
	@echo "Built $(words $(BINARIES)) programs into $(BIN_DIR)/."

# Pattern rule: compile one source into one binary, creating its folder first.
$(BIN_DIR)/%: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $<

# Compile everything, then run each program in order with a labeled banner.
run: all
	@for b in $(ORDER); do \
		echo ""; \
		echo "==================================================================="; \
		echo "  $$b"; \
		echo "==================================================================="; \
		$$b; \
	done

clean:
	@rm -rf $(BIN_DIR)
	@echo "Removed $(BIN_DIR)/."
