#ifndef __FLYING_H__
#define __FLYING_H__

#include "pokdec.h"

class Flying: public PokemonDecorator {
  public:
    explicit Flying(Pokemon* p);
    
    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
