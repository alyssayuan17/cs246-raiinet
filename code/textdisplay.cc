export module textdisplay;

import observer;

// TextDisplay: Text view of the board, printed in the format from the spec.
// Placeholder class; interface to be filled in from uml.pdf.
export class TextDisplay : public Observer {
  public:
    TextDisplay();
    ~TextDisplay() override;
};
