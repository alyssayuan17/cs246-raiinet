#include "flying.h"

Flying::Flying(Pokemon* p): PokemonDecorator{p} {}

void Flying::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 0);
}
