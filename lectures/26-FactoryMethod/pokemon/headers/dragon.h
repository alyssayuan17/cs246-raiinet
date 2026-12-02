#ifndef __DRAGON_H__
#define __DRAGON_H__

#include "pokdec.h"

class Dragon: public PokemonDecorator {
  public:
    explicit Dragon(Pokemon* p);
};

#endif
