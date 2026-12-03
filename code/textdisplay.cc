export module textdisplay;

import <iostream>;
import <memory>;
import observer;
import viewpoint;
import game;

// TextDisplay: Text view of the board, printed in the format from the spec.
// Player 1 is always on top; only the hidden values change with the viewer.
// It attaches itself to the Game when created and detaches when destroyed.
export class TextDisplay : public Observer {
    Game &game;
    std::unique_ptr<Viewpoint> view;   // whose pov to show
    std::ostream &out;

    void printPlayer(int player, int viewer) const;

  public:
    TextDisplay(Game &game, std::unique_ptr<Viewpoint> view, std::ostream &out);
    ~TextDisplay() override;

    void update() override;
};

TextDisplay::~TextDisplay() {
    game.detach(this);
}
