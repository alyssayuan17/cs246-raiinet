#include "pokemon.h"
#include "groundmove.h"
#include "exceptions.h"
#include "water.h"
#include "fire.h"
#include "grass.h"
#include <iostream>

Pokemon::Pokemon(std::string& n, std::vector<int> s):
        name{n}, stats{s}, moves{}, hp{2 * stats[0] + level + 10}, max_hp{this->hp} {
}

Pokemon::~Pokemon() {
    for (auto& m: moves) {
        delete m;
    }
}

void Pokemon::learn(GroundMove* m) {
    if (moves.size() == 4) {
        throw FourMoves{};
    }
    moves.emplace_back(m);
    std::cout << name << " learned " << m->getName() << "!" << std::endl;
}

void Pokemon::forget(GroundMove* m, const int n) {
    delete moves[n];
    moves[n] = m;
}

void Pokemon::attack(Pokemon& p) const {
    for (const auto& m: moves) {
        std::cout << name << " used " << m->getName() << "!" << std::endl;
        p.hitBy(*m);
    }
}
