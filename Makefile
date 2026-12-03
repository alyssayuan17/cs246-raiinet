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
  code/link.cc \
  code/link-impl.cc \
  code/player.cc \
  code/player-impl.cc \
  code/linkboostability.cc \
  code/linkboostability-impl.cc \
  code/downloadability.cc \
  code/downloadability-impl.cc \
  code/scanability.cc \
  code/scanability-impl.cc \
  code/polarizeability.cc \
  code/polarizeability-impl.cc \
  code/hideability.cc \
  code/hideability-impl.cc \
  code/iceability.cc \
  code/iceability-impl.cc \
  code/teleportability.cc \
  code/teleportability-impl.cc \
  code/firewallability.cc \
  code/firewallability-impl.cc \
  code/abilityfactory.cc \
  code/abilityfactory-impl.cc \
  code/main.cc

OBJ = $(SRC:.cc=.o)

# Dependencies / Modules (system headers to precompile as GCMS)
MODULES = memory variant stdexcept vector string fstream sstream map iostream functional \
	array utility cstdlib ctime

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
code/ability.o: code/abilityargs.o code/link.o
code/ability-impl.o: code/ability.o

code/link-impl.o: code/link.o

code/player.o: code/ability.o code/link.o
code/player-impl.o: code/player.o

code/linkboostability.o: code/ability.o
code/linkboostability-impl.o: code/linkboostability.o

code/downloadability.o: code/ability.o
code/downloadability-impl.o: code/downloadability.o

code/scanability.o: code/ability.o
code/scanability-impl.o: code/scanability.o

code/polarizeability.o: code/ability.o
code/polarizeability-impl.o: code/polarizeability.o

code/hideability.o: code/ability.o
code/hideability-impl.o: code/hideability.o

code/iceability.o: code/ability.o
code/iceability-impl.o: code/iceability.o

code/teleportability.o: code/ability.o
code/teleportability-impl.o: code/teleportability.o

code/firewallability.o: code/ability.o
code/firewallability-impl.o: code/firewallability.o

code/abilityfactory.o: code/ability.o
code/abilityfactory-impl.o: \
  code/abilityfactory.o \
  code/linkboostability.o \
  code/downloadability.o \
  code/scanability.o \
  code/polarizeability.o \
  code/hideability.o \
  code/iceability.o \
  code/teleportability.o \
  code/firewallability.o

code/main.o: code/ability.o code/abilityfactory.o code/link.o code/player.o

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
