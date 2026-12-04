module;
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
module xwindow;
import <iostream>;
import <cstdlib>;
import <string>;

using namespace std;

Xwindow::Xwindow(int width, int height) {

  d = XOpenDisplay(NULL);
  if (d == NULL) {
    cerr << "Cannot open display" << endl;
    exit(1);
  }
  s = DefaultScreen(d);
  w = XCreateSimpleWindow(d, RootWindow(d, s), 10, 10, width, height, 1,
                          BlackPixel(d, s), WhitePixel(d, s));
  XSelectInput(d, w, ExposureMask | KeyPressMask);
  XMapRaised(d, w);

  Pixmap pix = XCreatePixmap(d,w,width,
        height,DefaultDepth(d,DefaultScreen(d)));
  gc = XCreateGC(d, pix, 0,(XGCValues *)0);

  XFlush(d);
  XFlush(d);

  // Set up colours.
  XColor xcolour;
  Colormap cmap;
  // Same order as the enum in window.cc.
  const char *color_vals[25]={
      "white", "black", "red", "green", "blue",
      "cyan", "yellow", "magenta", "orange", "brown",
      "#1B1F2A",   // Background
      "#262C3A",   // SquareDark
      "#2E3546",   // SquareLight
      "#222837",   // Panel
      "#E8ECF4",   // TextMain
      "#8C95A8",   // TextDim
      "#4EA8FF",   // P1Colour
      "#FF6B9D",   // P2Colour
      "#23476E",   // P1Firewall
      "#6E2A45",   // P2Firewall
      "#3DDC97",   // DataColour
      "#FF5C5C",   // VirusColour
      "#5A6378",   // HiddenColour
      "#F5C542",   // PortColour
      "#7A5F1C"};  // PortDark

  cmap=DefaultColormap(d,DefaultScreen(d));
  for(int i=0; i < 25; ++i) {
      XParseColor(d,cmap,color_vals[i],&xcolour);
      XAllocColor(d,cmap,&xcolour);
      colours[i]=xcolour.pixel;
  }

  XSetForeground(d,gc,colours[Black]);

  // Make window non-resizeable.
  XSizeHints hints;
  hints.flags = (USPosition | PSize | PMinSize | PMaxSize );
  hints.height = hints.base_height = hints.min_height = hints.max_height = height;
  hints.width = hints.base_width = hints.min_width = hints.max_width = width;
  XSetNormalHints(d, w, &hints);

  XSynchronize(d,True);

  // Wait until the window is on screen, so the first drawing isn't lost.
  XSelectInput(d, w, ExposureMask);
  XFlush(d);
  XEvent event;
  XNextEvent(d, &event);
  XSelectInput(d, w, 0);
}

Xwindow::~Xwindow() {
  XFreeGC(d, gc);
  XCloseDisplay(d);
}

void Xwindow::fillRectangle(int x, int y, int width, int height, int colour) {
  XSetForeground(d, gc, colours[colour]);
  XFillRectangle(d, w, gc, x, y, width, height);
  XSetForeground(d, gc, colours[Black]);
}

void Xwindow::drawString(int x, int y, string msg, int colour) {
  XSetForeground(d, gc, colours[colour]);
  XDrawString(d, w, gc, x, y, msg.c_str(), msg.length());
  XSetForeground(d, gc, colours[Black]);
}


void Xwindow::fillCircle(int x, int y, int diameter, int colour) {
  XSetForeground(d, gc, colours[colour]);
  XFillArc(d, w, gc, x, y, diameter, diameter, 0, 360 * 64);
  XSetForeground(d, gc, colours[Black]);
}

int Xwindow::textWidth(const string &msg) const {
  return 6 * msg.length();
}
