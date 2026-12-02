#include "grass.h"

Grass::Grass(Pokemon* p): PokemonDecorator{p} {}

void Grass::hitBy(GroundMove& wm, const double mult) {
    p->hitBy(wm, mult * 0.5);
}
