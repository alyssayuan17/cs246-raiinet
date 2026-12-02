#ifndef __ROUTEFIVE_H__
#define __ROUTEFIVE_H__

#include "route.h"

class Route5: public Route {
  public:
    Route5(std::vector<std::string> s = {"Liepard", 
                                         "Trubbish",
                                         "Minccino", 
                                         "Gothita"},
           std::vector<double> c = {20, 40, 70, 100}
    ) : Route(s, c) {}
};

#endif
