#include "species.h"
#include "groundmove.h"
#include <iostream>

Species::Species(std::string name, std::vector<int> s): 
    Pokemon{name, s} {}

void Species::calcDamage(GroundMove& m, const double mult) {
    double tmp = (2 * level / 5 + 2) * m.getBP() / 50;
    if (m.getPS() == Category::Physical) {
        tmp *= 100.0 / stats[2]; // stats[2] = def
    } else {
        tmp *= 100.0 / stats[4]; // stats[4] = spdef
    }
    const int dmg = tmp * mult;
    std::cout << name << " took " << dmg << " damage!" << std::endl;
    hp -= dmg;
    if (hp > 0) {
        std::cout << name << " has " << hp << "/" << max_hp << " HP left." << std::endl;
    } else {
        std::cout << name << " fainted!" << std::endl;
    }
}

void Species::printHit(const double mult) const {
    if (mult == 0) {
        std::cout << "It doesn't affect " << name << "..." << std::endl;
    } else if (mult > 1) {
        std::cout << "It's super effective!" << std::endl;
    } else if (mult < 1) {
        std::cout << "It's not very effective..." << std::endl;
    }
}

void Species::hitBy(GroundMove& gm, const double mult) {
    if (hp <= 0) return;
    printHit(mult);
    if (mult != 0) {
        calcDamage(gm, mult);
    }
}
