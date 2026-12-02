#ifndef FACE_H
#define FACE_H

class Xwindow;

struct Face {
    int x, y, size, colour;
    Xwindow *w;

    Face( int x, int y, int colour, Xwindow *win, int size = 24 );
    virtual ~Face();

private:
    void drawBackground();
    void drawEyes();
    virtual void drawMouth() = 0;

public:
    // The behavior of interface method should not change, The face 
    // would look spooky if any of the components of a face is missing.
    void drawFace();
};

struct HappyFace : public Face {
    HappyFace( int x, int y, int colour, Xwindow *win, int size = 24 );
private:
    void drawMouth() override;
};

struct SadFace : public Face {
    SadFace( int x, int y, int colour, Xwindow *win, int size = 24 );
private:
    void drawMouth() override;
};

#endif
