export module graphicsdisplay;

import <memory>;
import <string>;
import <vector>;
import observer;
import viewpoint;
import game;
import xwindow;

// GraphicsDisplay: X11 window showing the board, with coloured links.
// Like TextDisplay, it attaches itself to the Game and redraws on update().
// Partial redraw: it remembers what it last drew, and only redraws the
// squares and player areas that changed.
export class GraphicsDisplay : public Observer {
    // What is drawn on one square.
    inline static const int Empty = 0;
    inline static const int Piece = 1;
    inline static const int ServerPort = 2;
    inline static const int Firewall = 3;

    // What one square looks like. Two equal Looks draw the same picture,
    // so update() can skip squares whose Look hasn't changed.
    struct Look {
        int kind;
        char symbol;         // what TextDisplay would print here
        int fill;            // main colour
        int ring;            // owner's colour (links and firewalls)
        std::string label;   // a link's "D3", "V1" or "?"
        bool operator==(const Look &other) const {
            return kind == other.kind && symbol == other.symbol && fill == other.fill &&
                   ring == other.ring && label == other.label;
        }
    };

    Game &game;                                    // not owned
    std::unique_ptr<Viewpoint> view;               // whose point of view to show
    Xwindow window;
    std::vector<Look> drawn;          // drawn[row * cols + col]: last drawn
    std::vector<std::string> shown;   // shown[player]: last panel contents

    Look lookOf(int row, int col, int viewer) const;
    void drawCell(int row, int col, const Look &look);
    std::vector<std::string> infoLines(int player, int viewer) const;
    void drawInfo(int player, int top, int viewer);
    void drawCentred(int centreX, int baseline, const std::string &text, int colour);
    int drawStat(int x, int baseline, const std::string &name, const std::string &value,
                 int colour);

  public:
    GraphicsDisplay(Game &game, std::unique_ptr<Viewpoint> view);
    ~GraphicsDisplay() override;

    void update() override;
};

GraphicsDisplay::~GraphicsDisplay() {
    game.detach(this);
}
