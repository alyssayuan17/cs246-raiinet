export module abilityargs;

import types;

export struct AbilityArgs {
    bool hasLinkId = false;
    char linkId = '\0';

    bool hasPos = false;
    Position pos{0, 0};

    bool hasDir = false;
    Direction dir = Direction::Up;

    bool hasPos2 = false;
    Position pos2{0, 0};
};