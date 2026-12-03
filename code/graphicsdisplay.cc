export module graphicsdisplay;

import observer;

// GraphicsDisplay: X11 graphical view of the board with coloured revealed links.
// Placeholder class; interface to be filled in from uml.pdf.
export class GraphicsDisplay : public Observer {
  public:
    GraphicsDisplay();
    ~GraphicsDisplay() override;
};

GraphicsDisplay::~GraphicsDisplay() {}
