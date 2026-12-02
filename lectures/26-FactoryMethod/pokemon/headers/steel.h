#ifndef __STEEL_H__
#define __STEEL_H__

#include "pokdec.h"

class Steel: public PokemonDecorator {
  public:
    explicit Steel(Pokemon* p);
    
    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
