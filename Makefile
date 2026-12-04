# == Usage ==
# make:                  compiles dependencies listed in MODULES and source listed in SRC
# make run:              compiles and runs executable listed in TARGET
# make run ARGS="x y z": compiles and runs executable passing in x y z as parameters
# make clean:            removes executable and all compiled dependencies
#
# Course template, with SRC and MODULES filled in for RAIInet.
# On a Mac (no g++-15.2.0), build with:
#   make COMP=g++-15 SYSROOT="-isysroot $(xcrun --show-sdk-path)"

# Target executable
TARGET = raiinet

# Source files, in dependency order: each module comes before any file
# that imports it (interface .cc files first, then -impl.cc, then main).
SRC = code/types.cc \
      code/options.cc \
      code/observer.cc \
      code/subject.cc \
      code/link.cc \
      code/celleffect.cc \
      code/serverporteffect.cc \
      code/firewalleffect.cc \
      code/cell.cc \
      code/board.cc \
      code/ability.cc \
      code/linkboostability.cc \
      code/firewallability.cc \
      code/downloadability.cc \
      code/scanability.cc \
      code/polarizeability.cc \
      code/hideability.cc \
      code/iceability.cc \
      code/teleportability.cc \
      code/abilityfactory.cc \
      code/player.cc \
      code/game.cc \
      code/viewpoint.cc \
      code/activeplayerview.cc \
      code/fixedplayerview.cc \
      code/textdisplay.cc \
      code/window.cc \
      code/graphicsdisplay.cc \
      code/controller.cc \
      code/options-impl.cc \
      code/observer-impl.cc \
      code/subject-impl.cc \
      code/viewpoint-impl.cc \
      code/activeplayerview-impl.cc \
      code/fixedplayerview-impl.cc \
      code/textdisplay-impl.cc \
      code/window-impl.cc \
      code/graphicsdisplay-impl.cc \
      code/link-impl.cc \
      code/celleffect-impl.cc \
      code/serverporteffect-impl.cc \
      code/firewalleffect-impl.cc \
      code/cell-impl.cc \
      code/board-impl.cc \
      code/ability-impl.cc \
      code/linkboostability-impl.cc \
      code/firewallability-impl.cc \
      code/downloadability-impl.cc \
      code/scanability-impl.cc \
      code/polarizeability-impl.cc \
      code/hideability-impl.cc \
      code/iceability-impl.cc \
      code/teleportability-impl.cc \
      code/abilityfactory-impl.cc \
      code/player-impl.cc \
      code/game-impl.cc \
      code/controller-impl.cc \
      code/main.cc

# Dependencies / Modules (every standard header the code imports)
MODULES = memory variant stdexcept vector string fstream sstream map iostream \
          functional utility cstdlib ctime cctype

ARGS =

# =============================================================================

COMP = g++-15.2.0
COMPFLAGS = -fno-elide-constructors -Wall -std=c++20 -fmodules-ts $(SYSROOT)
MODULEDIR = gcm.cache

all: $(TARGET)

$(TARGET): $(SRC) $(MODULEDIR) # Dependencies for TARGET: SRC and MODULEDIR
	@$(COMP) $(COMPFLAGS) -g $(SRC) -o $@ -lX11

$(MODULEDIR): # To create MODULEDIR: compile all modules listed in MODULES
	@$(COMP) $(COMPFLAGS) -c -x c++-system-header $(MODULES)

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -rf $(TARGET) $(MODULEDIR)
