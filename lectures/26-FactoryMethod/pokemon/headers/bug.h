#ifndef __BUG_H__
#define __BUG_H__

#include "pokdec.h"

class Bug: public PokemonDecorator {
  public:
    explicit Bug(Pokemon* p);
    
    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
