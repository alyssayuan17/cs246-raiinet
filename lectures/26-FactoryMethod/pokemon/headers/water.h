#ifndef __WATER_H__
#define __WATER_H__

#include "pokdec.h"

class Water: public PokemonDecorator {
  public:
    explicit Water(Pokemon* p);
};

#endif
