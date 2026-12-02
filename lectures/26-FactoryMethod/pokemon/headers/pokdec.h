#ifndef __DECORATOR_H__
#define __DECORATOR_H__

#include "pokemon.h"

class PokemonDecorator: public Pokemon {
  protected:
    Pokemon* p;
  public:
    explicit PokemonDecorator(Pokemon* p);
    virtual ~PokemonDecorator() = 0;

    void hitBy(GroundMove& wm, const double mult = 1) override;
};


#endif
