#include "rock.h"

Rock::Rock(Pokemon* p): PokemonDecorator{p} {}

void Rock::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 2);
}
