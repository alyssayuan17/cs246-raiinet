#include "electric.h"

Electric::Electric(Pokemon* p): PokemonDecorator{p} {}

void Electric::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 2);
}
