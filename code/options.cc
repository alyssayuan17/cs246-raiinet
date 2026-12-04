export module options;

import <string>;
import <vector>;

// Settings from the command line, e.g. ./raiinet -ability1 LFDSP -graphics
// Index 0 is player 1 and index 1 is player 2, same as Link::getOwner().
export struct Options {
    std::vector<std::string> abilities = std::vector<std::string>(2, "LFDSP");   // default order from the spec
    std::vector<std::string> linkFiles = std::vector<std::string>(2, "");        // "" means random order
    bool graphics = false;
};

// Each player chooses 5 ability cards (IDs 1 to 5), at most 2 of each kind.
export inline const int AbilitiesPerPlayer = 5;
export inline const int MaxCopies = 2;

// PLACEHOLDER - expected to change. Owner: Alyssa (AbilityFactory).
// TODO: get these letters from AbilityFactory, so adding an ability only
// needs a new registry entry.
// Options relies on: one letter per ability, no letter used twice.
export inline const std::string KnownAbilities = "LFDSPHIT";

// Reads the arguments after the program name.
// Throws std::invalid_argument for an unknown flag, a missing value, or a
// bad ability order.
export Options parseOptions(const std::vector<std::string> &args,
                            const std::string &known = KnownAbilities);

// Reads the command-line argument array, skipping the program name.
export Options parseOptions(int argc, char *argv[]);

// Throws std::invalid_argument unless order is exactly 5 letters from known,
// with at most 2 of each.
export void checkAbilityOrder(const std::string &order, const std::string &known);
