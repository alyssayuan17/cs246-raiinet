#ifndef __SPECIES_H__
#define __SPECIES_H__

#include "pokemon.h"
#include <string>
class Move;

class Species: public Pokemon {
    void calcDamage(GroundMove& m, const double mult);
    void printHit(const double mult) const;
  public:
    Species(std::string name, std::vector<int> s);

    void hitBy(GroundMove& wm, const double mult = 1) override;
};

#endif
