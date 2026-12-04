module;
#include <X11/Xlib.h>
export module xwindow;
import <iostream>;
import <string>;

export class Xwindow {
  Display *d;
  Window w;
  int s;
  GC gc;
  unsigned long colours[25];   // one per colour in the enum below

  // Not copyable: two copies would close the same X connection twice.
  // Declared private and never defined, so any copy is a compile error.
  Xwindow(const Xwindow&);
  Xwindow &operator=(const Xwindow&);

 public:
  Xwindow(int width=500, int height=500);  // Constructor; displays the window.
  ~Xwindow();                              // Destructor; destroys the window.

  // Available colours. The first ten are the course's; the rest are the
  // RAIInet theme (set as hex values in window-impl.cc).
  enum {White=0, Black, Red, Green, Blue, Cyan, Yellow, Magenta, Orange, Brown,
        Background, SquareDark, SquareLight, Panel, TextMain, TextDim,
        P1Colour, P2Colour, P1Firewall, P2Firewall,
        DataColour, VirusColour, HiddenColour, PortColour, PortDark};

  // Draws a rectangle
  void fillRectangle(int x, int y, int width, int height, int colour=Black);

  // Draws a filled circle; (x, y) is the top-left of its bounding square.
  void fillCircle(int x, int y, int diameter, int colour=Black);

  // Draws a string; (x, y) is the left end of the text's baseline.
  void drawString(int x, int y, std::string msg, int colour=Black);

  // Width of msg in pixels, so text can be centred (X's default font is
  // 6 pixels per letter).
  int textWidth(const std::string &msg) const;

};

