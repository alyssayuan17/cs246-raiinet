#include "groundmove.h"
#include "pokemon.h"
#include "termcodes.h"

GroundMove::GroundMove(std::string n, Category c, int base, int pp): name{n}, cat{c}, bp{base}, pp{pp} {}

int GroundMove::getBP() const {
    return bp;
}

Category GroundMove::getPS() const {
    return cat;
}

std::string GroundMove::getName() const {
    return GROUND + name + RESET;
}

void GroundMove::use() {
    --pp;
}
