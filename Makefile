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
  code/celleffect.cc code/celleffect-impl.cc \
  code/cell.cc code/cell-impl.cc \
  code/serverporteffect.cc code/serverporteffect-impl.cc \
  code/firewalleffect.cc code/firewalleffect-impl.cc \
  code/board.cc code/board-impl.cc \
  code/observer.cc code/observer-impl.cc \
  code/subject.cc code/subject-impl.cc \
  code/viewpoint.cc code/viewpoint-impl.cc \
  code/activeplayerview.cc code/activeplayerview-impl.cc \
  code/fixedplayerview.cc code/fixedplayerview-impl.cc \
  code/textdisplay.cc code/textdisplay-impl.cc \
  code/graphicsdisplay.cc code/graphicsdisplay-impl.cc \
  code/options.cc code/options-impl.cc \
  code/game.cc code/game-impl.cc \
  code/controller.cc code/controller-impl.cc \
  code/main.cc

OBJ = $(SRC:.cc=.o)

# Dependencies / Modules (system headers to precompile as GCMS)
MODULES = memory variant stdexcept vector string fstream sstream map iostream functional \
	utility cstdlib ctime cctype

ARGS =

# =============================================================================

UNAME_S := $(shell uname -s)

# Use GCC's header-unit cache. Override CXX/CXXH for other GCC installations.
ifneq ($(filter default undefined,$(origin CXX)),)
ifeq ($(UNAME_S),Darwin)
CXX := g++-15
else
CXX := $(shell command -v g++20 >/dev/null 2>&1 && echo g++20 || echo g++)
endif
endif
CXXH ?= g++20h
CXXFLAGS ?= -fno-elide-constructors -Wall -std=c++20 -fmodules-ts
ifeq ($(UNAME_S),Darwin)
CPPFLAGS += -isysroot $(shell xcrun --show-sdk-path)
endif
MODULEDIR = gcm.cache
HEADERUNITS = $(MODULEDIR)/.headers
HAVE_CXXH := $(shell test -n "$(CXXH)" && command -v "$(CXXH)" >/dev/null 2>&1 && echo yes || echo no)

.PHONY: all run clean

all: $(TARGET)

# --- Module dependency edges (GCC requires imports built first) ---
code/ability.o: code/types.o code/link.o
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

code/celleffect.o: code/link.o
code/celleffect-impl.o: code/celleffect.o
code/cell.o: code/celleffect.o code/link.o
code/cell-impl.o: code/cell.o
code/serverporteffect.o: code/celleffect.o code/link.o
code/serverporteffect-impl.o: code/serverporteffect.o
code/firewalleffect.o: code/celleffect.o code/link.o
code/firewalleffect-impl.o: code/firewalleffect.o
code/board.o: code/types.o code/cell.o code/link.o
code/board-impl.o: code/board.o code/serverporteffect.o

code/observer-impl.o: code/observer.o
code/subject.o: code/observer.o
code/subject-impl.o: code/subject.o
code/viewpoint.o: code/game.o
code/viewpoint-impl.o: code/viewpoint.o
code/activeplayerview.o code/fixedplayerview.o: code/viewpoint.o
code/activeplayerview-impl.o: code/activeplayerview.o
code/fixedplayerview-impl.o: code/fixedplayerview.o
code/textdisplay.o: code/observer.o code/viewpoint.o code/game.o
code/graphicsdisplay.o: code/observer.o
code/textdisplay-impl.o: code/textdisplay.o
code/graphicsdisplay-impl.o: code/graphicsdisplay.o

code/options-impl.o: code/options.o
code/game.o: code/subject.o code/types.o code/options.o code/player.o code/board.o
code/game-impl.o: code/game.o code/abilityfactory.o code/firewalleffect.o
code/controller.o: code/game.o
code/controller-impl.o: code/controller.o
code/main.o: code/options.o code/game.o code/controller.o code/textdisplay.o code/activeplayerview.o

$(TARGET): $(OBJ)
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -g $(OBJ) -o $@

%.o: %.cc $(HEADERUNITS)
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -g -c $< -o $@

$(HEADERUNITS): Makefile
	@if [ "$(HAVE_CXXH)" = "yes" ]; then \
		$(CXXH) $(MODULES); \
	else \
		$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -x c++-system-header $(MODULES); \
	fi
	@touch $@

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR) code/*.o
