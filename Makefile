# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            deletes executable and all compiled dependencies

# Target executable
TARGET = main

# Source files
SRC = code/main.cc

# Dependencies / Modules (system headers to precompile as GCMS)
MODULES = memory variant stdexcept vector string fstream sstream map iostream

ARGS =

# =============================================================================

# Prefer the course toolchain if installed; override with `make CXX=...`
CXX ?= g++-15
CXXFLAGS ?= -fno-elide-constructors -Wall -std=c++20 -fmodules-ts

MODULEDIR = gcm.cache

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR)
	@$(CXX) $(CXXFLAGS) -g $(SRC) -o $@

$(MODULEDIR):
	@$(CXX) $(CXXFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR) *.o
