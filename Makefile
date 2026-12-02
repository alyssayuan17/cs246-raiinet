# == Usage ==
# make:                  builds executable listed in TARGET
# make run:              builds and runs executable listed in TARGET
# make run ARGS="x y z": builds and runs executable passing in x y z as parameters
# make clean:            deletes executable and compiled artifacts

# Target executable
TARGET = main

# Source files (keep this list explicit while you\x27re early in the project)
SRC = \
  code/types.cc \
  code/abilityargs.cc \
  code/ability.cc \
  code/ability-impl.cc \
  code/main.cc

OBJ = $(SRC:.cc=.o)

# Dependencies / Modules (system headers to precompile as GCMS)
MODULES = memory variant stdexcept vector string fstream sstream map iostream

ARGS =

# =============================================================================

UNAME_S := $(shell uname -s)

# Defaults:
# - macOS: use Apple clang (works with macOS headers out of the box)
# - Linux/Waterloo: prefer the CS246 wrappers (g++20, g++20h) if available.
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

# --- Module dependency edges (GCC requires imports built first) ---
code/abilityargs.o: code/types.o
code/ability.o: code/abilityargs.o
code/ability-impl.o: code/ability.o
code/main.o: code/ability.o

$(TARGET): $(MODULEDIR) $(OBJ)
	@$(CXX) $(CXXFLAGS) -g $(OBJ) -o $@

%.o: %.cc
	@$(CXX) $(CXXFLAGS) -g -c $< -o $@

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
	@rm -rf $(TARGET) $(MODULEDIR) code/*.o
