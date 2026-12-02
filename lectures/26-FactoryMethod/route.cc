#include "route.h"
#include "species.h"
#include <iostream>
#include <utility>
#include <random> // for RNG
// https://stackoverflow.com/questions/7560114/random-number-c-in-some-range

Route::Route(std::vector<std::string> s, std::vector<double> c):
    spawns{std::move(s)}, chances{std::move(c)} {}

Route::~Route() = default;

Pokemon* Route::spawn() {
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::uniform_int_distribution<> dist{1, 100};
    // generate a pseudo-random int between 0 and 100, inclusive
    const int index = dist(gen);
    int i = 0;
    for (const auto& chance: chances) {
        if (index <= chance) {
            // I guess every pokemon has these base stats
            return new Species{spawns[i], {80, 80, 80, 80, 80, 80}};
        }
        ++i;
    }
}
