#include "turtle.h"
#include "window.h"
//#include <ctime>
#include <iostream>

int main() {
    Xwindow win;
    RedTurtle rt{100, 50, &win};
    GreenTurtle gt{100, 100, &win};
    Leo leo{200, 200, &win};
    Don don{250, 200, &win};
    Raph raph{300, 200, &win};
    Mike mike{350, 200, &win};

    rt.drawTurtle();
    gt.drawTurtle();
    leo.drawTurtle();
    don.drawTurtle();
    raph.drawTurtle();
    mike.drawTurtle();

    char c;
    std::cin >> std::noskipws;
    std::cin >> c;
}
