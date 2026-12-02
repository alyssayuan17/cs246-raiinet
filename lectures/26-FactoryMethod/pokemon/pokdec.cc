#include "pokdec.h"
#include <utility>

PokemonDecorator::PokemonDecorator(Pokemon* p): Pokemon{*p}, p{p} {}

PokemonDecorator::~PokemonDecorator() {
    delete p;
}

void PokemonDecorator::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult);
}
