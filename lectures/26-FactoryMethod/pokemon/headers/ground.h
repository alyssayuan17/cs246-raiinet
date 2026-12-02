#ifndef __GROUND_H__
#define __GROUND_H__

#include "pokdec.h"

class Ground: public PokemonDecorator {
  public:
    explicit Ground(Pokemon* p);
};

#endif
