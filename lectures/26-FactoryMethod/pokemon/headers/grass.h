#ifndef __GRASS_H__
#define __GRASS_H__

#include "pokdec.h"

class Grass: public PokemonDecorator {
  public:
    explicit Grass(Pokemon* p);

    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
