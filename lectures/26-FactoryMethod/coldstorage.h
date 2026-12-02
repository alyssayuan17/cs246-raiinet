#ifndef __COLDSTORAGE_H__
#define __COLDSTORAGE_H__

#include "route.h"

class ColdStorage: public Route {
  public:
    ColdStorage(std::vector<std::string> s = {"Herdier", 
                                              "Timburr",
                                              "Minccino", 
                                              "Vanillite"},
           std::vector<double> c = {35, 55, 70, 100}
    ) : Route{s, c} {}
};

#endif
