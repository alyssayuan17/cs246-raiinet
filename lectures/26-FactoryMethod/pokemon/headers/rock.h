#ifndef __ROCK_H__
#define __ROCK_H__

#include "pokdec.h"

class Rock: public PokemonDecorator {
  public:
    explicit Rock(Pokemon* p);
    
    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
