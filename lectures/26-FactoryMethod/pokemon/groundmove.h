#ifndef __GROUNDMOVE_H__
#define __GROUNDMOVE_H__

#include <string>

class Pokemon;

enum class Category {
    Physical,
    Special
};

class GroundMove {
  protected:
    std::string name;
    const Category cat;
    const int bp;
    int pp;
  public:
    GroundMove(std::string n, Category c, int base, int pp);

    int getBP() const;
    Category getPS() const;
    std::string getName() const;
    void use();
};

#endif
