#include "steel.h"

Steel::Steel(Pokemon* p): PokemonDecorator{p} {}

void Steel::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 2);
}
