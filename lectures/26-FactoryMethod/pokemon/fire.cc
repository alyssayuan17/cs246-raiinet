#include "fire.h"

Fire::Fire(Pokemon* p): PokemonDecorator{p} {}

void Fire::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 2);
}
