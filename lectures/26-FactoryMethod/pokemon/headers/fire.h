#ifndef __FIRE_H__
#define __FIRE_H__

#include "pokdec.h"

class Fire: public PokemonDecorator {
  public:
    explicit Fire(Pokemon* p);
    
    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
