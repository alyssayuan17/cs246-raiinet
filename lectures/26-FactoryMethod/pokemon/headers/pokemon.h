#ifndef __POKEMON_H__
#define __POKEMON_H__

#include <string>
#include <vector>
#include <iostream>

class GroundMove;

class Pokemon {
  protected:
    std::string name;
    std::vector<int> stats;
    std::vector<GroundMove*> moves;
    int level = 100;
    int hp;
    int max_hp;

    void forget(GroundMove* m, const int n);
  public:
    Pokemon(std::string& n, std::vector<int> s); 
    virtual ~Pokemon() = 0;

    virtual void hitBy(GroundMove& wm, const double mult = 1) = 0;

    void learn(GroundMove* m);
    void attack(Pokemon& p) const;
};

#endif
