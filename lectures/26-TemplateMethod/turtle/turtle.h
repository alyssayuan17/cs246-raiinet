#ifndef TURTLE_H
#define TURTLE_H

class Xwindow;

class Turtle {
  protected:
    int x;
    int y;
    Xwindow *w;

  private:
    void drawHead();
    void drawFeet();

  protected:
    virtual void drawShell() = 0;

  public:
    Turtle(int x, int y, Xwindow *w);
    void drawTurtle();
};

class RedTurtle : public Turtle {
  protected:
    void drawShell() override;

  public:
    RedTurtle(int x, int y, Xwindow *w);
};

class GreenTurtle : public Turtle {
  protected:
    void drawShell() override;

  public:
    GreenTurtle(int x, int y, Xwindow *w);
};

class NinjaTurtle : public GreenTurtle {
    void drawShell() override;

    virtual void drawSash() = 0;

  public:
    NinjaTurtle(int x, int y, Xwindow *w);
};

class Leo : public NinjaTurtle {
    void drawSash() override;

  public:
    Leo(int x, int y, Xwindow *w);
};

class Don : public NinjaTurtle {
    void drawSash() override;

  public:
    Don(int x, int y, Xwindow *w);
};

class Raph : public NinjaTurtle {
    void drawSash() override;

  public:
    Raph(int x, int y, Xwindow *w) ;
};

class Mike : public NinjaTurtle {
    void drawSash() override;

  public:
    Mike(int x, int y, Xwindow *w);
};

#endif
