#include "face.h"
#include "window.h"

Face::Face(int x, int y, int colour, Xwindow *win, int size )
    : x{x}, y{y}, size{size}, colour{colour}, w{win} {}
    
Face::~Face() {}

void Face::drawBackground() {
    w->fillRectangle(x, y, size, size, colour);
}

void Face::drawEyes() {
    int eyeSize = size / 6;
    w->fillCircle(y + eyeSize, x + eyeSize, eyeSize, 1);
    w->fillCircle(y + eyeSize * 4, x + eyeSize, eyeSize, 1);
}

void Face::drawFace() {
    drawBackground();
    drawEyes();
    drawMouth();
}

HappyFace::HappyFace(int x, int y, int colour, Xwindow *win, int size )
    : Face{x, y, colour, win, size} {}

void HappyFace::drawMouth() {
    int x1 = x + size / 4 * 2;
    int y1 = y + size / 6;
    int width = size / 6 * 4;
    int height = size / 5;
    w->drawArc(y1, x1, width, height, 0, -180);
}

SadFace::SadFace(int x, int y, int colour, Xwindow *win, int size )
    : Face{x, y, colour, win, size} {}

void SadFace::drawMouth() {
    int x1 = x + size / 4 * 3;
    int y1 = y + size / 6;
    int width = size / 6 * 4;
    int height = size / 5;
    w->drawArc(y1, x1, width, height, 0, 180);
}

