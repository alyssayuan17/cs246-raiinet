#ifndef __ELECTRIC_H__
#define __ELECTRIC_H__

#include "pokdec.h"

class Electric: public PokemonDecorator {
  public:
    explicit Electric(Pokemon* p);

    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
