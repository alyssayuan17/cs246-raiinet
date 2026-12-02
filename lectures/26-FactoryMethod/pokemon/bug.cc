#include "bug.h"

Bug::Bug(Pokemon* p): PokemonDecorator{p} {}

void Bug::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 0.5);
}
