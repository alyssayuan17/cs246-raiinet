#include "turtle.h"
#include "window.h"

void Turtle::drawHead() {
    w->fillCircle(x, y, 15, 3);
}

void Turtle::drawFeet() {
    w->fillCircle(x + 17, y + 14, 6, 3);
    w->fillCircle(x + 37, y + 14, 6, 3);
}

Turtle::Turtle(int x, int y, Xwindow *w) : x{x}, y{y}, w{w} {}

void Turtle::drawTurtle() {
    drawHead();
    drawFeet();
    drawShell();
}


void RedTurtle::drawShell() {
    w->fillArc(x + 10, y - 5, 40, 40, 180, -180, 2);
}

RedTurtle::RedTurtle(int x, int y, Xwindow *w) : Turtle{x, y, w} {}

void GreenTurtle::drawShell() {
    w->fillArc(x + 10, y - 5, 40, 40, 180, -180, 10);
}

GreenTurtle::GreenTurtle(int x, int y, Xwindow *w) : Turtle{x, y, w} {}

void NinjaTurtle::drawShell() {
    GreenTurtle::drawShell();
    drawSash();
}

NinjaTurtle::NinjaTurtle(int x, int y, Xwindow *w) : GreenTurtle{x, y, w} {}

void Leo::drawSash() {
    w->fillRectangle(x + 27, y - 5, 5, 20, 5);
}

Leo::Leo(int x, int y, Xwindow *w) : NinjaTurtle{x, y, w} {}

void Don::drawSash() {
    w->fillRectangle(x + 27, y - 5, 5, 20, 7);
}

Don::Don(int x, int y, Xwindow *w) : NinjaTurtle{x, y, w} {}

void Raph::drawSash() {
    w->fillRectangle(x + 27, y - 5, 5, 20, 2);
}

Raph::Raph(int x, int y, Xwindow *w) : NinjaTurtle{x, y, w} {}

void Mike::drawSash() {
    w->fillRectangle(x + 27, y - 5, 5, 20, 8);
}

Mike::Mike(int x, int y, Xwindow *w) : NinjaTurtle{x, y, w} {}

