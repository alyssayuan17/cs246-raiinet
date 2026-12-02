#include "window.h"
#include "face.h"
#include <iostream>

int main() {
    Xwindow win;
    HappyFace face1{150, 150, 3, &win, 40};
    SadFace face2{200, 200, 4, &win, 60};
    SadFace *face3 = new SadFace{50, 50, 6, &win, 50};

    face1.drawFace();
    face2.drawFace();
    face3->drawFace();

    char x;
    std::cin >> std::noskipws;
    std::cin >> x;
    delete face3;
}
