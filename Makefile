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

UNAME_S := $(shell uname -s)

# Defaults:
# - macOS: use Apple clang (works with macOS headers out of the box)
# - Linux/Waterloo: prefer the CS246 wrappers (`g++20`, `g++20h`) if available.
ifeq ($(UNAME_S),Darwin)
CXX ?= c++
CXXFLAGS ?= -Wall -std=c++20
MODULEDIR :=
else
CXX ?= g++20
CXXH ?= g++20h
CXXFLAGS ?= -fno-elide-constructors -Wall -std=c++20 -fmodules-ts
MODULEDIR ?= gcm.cache
HAVE_CXXH := $(shell command -v $(CXXH) >/dev/null 2>&1 && echo yes || echo no)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR)
	@$(CXX) $(CXXFLAGS) -g $(SRC) -o $@

ifneq ($(MODULEDIR),)
$(MODULEDIR):
	@if [ "$(HAVE_CXXH)" = "yes" ]; then \
		$(CXXH) $(MODULES); \
	else \
		$(CXX) $(CXXFLAGS) -c -x c++-system-header $(MODULES); \
	fi
endif

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR) *.o
