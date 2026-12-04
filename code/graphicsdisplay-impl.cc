module graphicsdisplay;

import <memory>;
import <string>;
import <sstream>;
import <vector>;
import <utility>;
import viewpoint;
import game;
import types;
import board;
import cell;
import player;
import link;
import xwindow;

using namespace std;

const int CellSize = 60;     // pixels per board square
const int Pad = 16;          // space around the board and panels
const int InfoHeight = 110;  // pixels for each player's panel

// Pixel position of the board's top-left corner.
const int BoardX = Pad;
const int BoardY = InfoHeight;

// Turns a number or a letter into a string, e.g. 3 -> "3", 'a' -> "a".
string asString(int n) {
    ostringstream out;
    out << n;
    return out.str();
}

string asString(char c) {
    ostringstream out;
    out << c;
    return out.str();
}

// Colour of each player: links' rings, firewalls and panel headers.
int playerColour(int player) {
    if (player == 0) return Xwindow::P1Colour;
    return Xwindow::P2Colour;
}

int squareColour(int row, int col) {
    if ((row + col) % 2 == 0) return Xwindow::SquareLight;
    return Xwindow::SquareDark;
}

int linkTextColour(int fill) {
    if (fill == Xwindow::HiddenColour) return Xwindow::TextMain;
    return Xwindow::Background;
}

GraphicsDisplay::GraphicsDisplay(Game &game, unique_ptr<Viewpoint> view)
    : game{game}, view{std::move(view)},
      window{game.getBoard().getCols() * CellSize + 2 * Pad,
             game.getBoard().getRows() * CellSize + 2 * InfoHeight},
      drawn(game.getBoard().getRows() * game.getBoard().getCols(),
            Look{Empty, ' ', -1, -1, ""}),
      shown(game.playerCount()) {
    int boardWidth = game.getBoard().getCols() * CellSize;
    int boardHeight = game.getBoard().getRows() * CellSize;

    // Drawn once: the background and a frame around the board.
    window.fillRectangle(0, 0, boardWidth + 2 * Pad, boardHeight + 2 * InfoHeight,
                         Xwindow::Background);
    window.fillRectangle(BoardX - 3, BoardY - 3, boardWidth + 6, boardHeight + 6,
                         Xwindow::Panel);

    game.attach(this);
    update();   // draw the starting board right away
}

// Writes text with its middle at centreX.
void GraphicsDisplay::drawCentred(int centreX, int baseline, const string &text, int colour) {
    window.drawString(centreX - window.textWidth(text) / 2, baseline, text, colour);
}

// What the square at (row, col) should look like to viewer.
GraphicsDisplay::Look GraphicsDisplay::lookOf(int row, int col, int viewer) const {
    const Cell &cell = game.getBoard().cellAt(Position{row, col});
    char symbol = cell.symbol();
    const Link *link = cell.getOccupant();

    if (link) {
        // Hiding uses displayFor, the same as TextDisplay: "?" if hidden.
        string label = link->displayFor(viewer);
        int fill = Xwindow::HiddenColour;
        if (label[0] == 'D') fill = Xwindow::DataColour;
        if (label[0] == 'V') fill = Xwindow::VirusColour;
        return Look{Piece, symbol, fill, playerColour(link->getOwner()), label};
    }
    if (symbol == 'S') {
        return Look{ServerPort, symbol, Xwindow::PortColour, -1, ""};
    }
    if (symbol == 'm') {
        return Look{Firewall, symbol, Xwindow::P1Firewall, Xwindow::P1Colour, ""};
    }
    if (symbol == 'w') {
        return Look{Firewall, symbol, Xwindow::P2Firewall, Xwindow::P2Colour, ""};
    }
    // Empty square: a checkerboard of two dark shades.
    int shade = squareColour(row, col);
    return Look{Empty, symbol, shade, -1, ""};
}

void GraphicsDisplay::drawCell(int row, int col, const Look &look) {
    int x = BoardX + col * CellSize;
    int y = BoardY + row * CellSize;
    int middle = x + CellSize / 2;

    // Every square starts as its checkerboard shade.
    int shade = squareColour(row, col);
    window.fillRectangle(x, y, CellSize, CellSize, shade);

    if (look.kind == Piece) {
        // A round piece: a ring in the owner's colour around its type colour.
        window.fillCircle(x + 5, y + 5, CellSize - 10, look.ring);
        window.fillCircle(x + 9, y + 9, CellSize - 18, look.fill);
        int text = linkTextColour(look.fill);
        drawCentred(middle, y + CellSize / 2 - 1, asString(look.symbol), text);
        drawCentred(middle, y + CellSize / 2 + 14, look.label, text);
    } else if (look.kind == ServerPort) {
        // A gold square with a darker middle.
        window.fillRectangle(x + 8, y + 8, CellSize - 16, CellSize - 16, look.fill);
        window.fillRectangle(x + 11, y + 11, CellSize - 22, CellSize - 22, Xwindow::PortDark);
        drawCentred(middle, y + CellSize / 2 + 5, "S", look.fill);
    } else if (look.kind == Firewall) {
        // A tinted square with a border in the owner's colour.
        window.fillRectangle(x + 6, y + 6, CellSize - 12, CellSize - 12, look.ring);
        window.fillRectangle(x + 8, y + 8, CellSize - 16, CellSize - 16, look.fill);
        drawCentred(middle, y + CellSize / 2 + 5, asString(look.symbol), look.ring);
    }
}

// Draws "Data 2" with a dim name and a coloured number; returns where the
// next one starts.
int GraphicsDisplay::drawStat(int x, int baseline, const string &name, const string &value,
                              int colour) {
    window.drawString(x, baseline, name, Xwindow::TextDim);
    x += window.textWidth(name);
    window.drawString(x, baseline, value, colour);
    return x + window.textWidth(value) + 24;
}

// The same information TextDisplay prints, one string per line. update()
// compares these to decide whether the panel needs redrawing.
vector<string> GraphicsDisplay::infoLines(int player, int viewer) const {
    const Player &owner = game.getPlayer(player);
    vector<string> lines;
    if (game.currentPlayer() == player) lines.emplace_back("turn");
    else lines.emplace_back("waiting");
    lines.emplace_back(asString(owner.getDownloadedData()));
    lines.emplace_back(asString(owner.getDownloadedVirus()));
    lines.emplace_back(asString(game.abilitiesLeft(player)));
    for (int i = 0; i < LinksPerPlayer; ++i) {
        const Link *link = owner.findOwnedLink(linkIdFor(player, i));
        lines.emplace_back(asString(link->getId()) + " " + link->displayFor(viewer));
    }
    return lines;
}

// A player's panel: name, turn tag, download counts, abilities, then one
// chip per link. Partial redraw: skipped if nothing in it changed.
void GraphicsDisplay::drawInfo(int player, int top, int viewer) {
    vector<string> lines = infoLines(player, viewer);
    string contents;
    for (const string &line : lines) contents += line + "\n";
    if (contents == shown[player]) return;

    int width = game.getBoard().getCols() * CellSize;   // panel lines up with the board
    int colour = playerColour(player);

    // Card, with a stripe in the player's colour down its left side.
    window.fillRectangle(Pad, top + 8, width, InfoHeight - 16, Xwindow::Panel);
    window.fillRectangle(Pad, top + 8, 4, InfoHeight - 16, colour);

    // Header: "PLAYER 1", and a tag if it is their turn.
    int left = Pad + 16;
    window.drawString(left, top + 30, "PLAYER " + asString(player + 1), colour);
    if (lines[0] == "turn") {
        string tag = "YOUR TURN";
        int tagWidth = window.textWidth(tag) + 16;
        int tagX = Pad + width - tagWidth - 12;
        window.fillRectangle(tagX, top + 15, tagWidth, 20, colour);
        drawCentred(tagX + tagWidth / 2, top + 30, tag, Xwindow::Background);
    }

    // Stats: dim names, bright numbers.
    int x = left;
    x = drawStat(x, top + 52, "Data ", lines[1], Xwindow::DataColour);
    x = drawStat(x, top + 52, "Virus ", lines[2], Xwindow::VirusColour);
    drawStat(x, top + 52, "Abilities ", lines[3], Xwindow::TextMain);

    // One chip per link, coloured by what this viewer can see.
    int gap = 6;
    int chipWidth = (width - 32 - gap * (LinksPerPlayer - 1)) / LinksPerPlayer;
    for (int i = 0; i < LinksPerPlayer; ++i) {
        string chip = lines[i + 4];   // e.g. "a D3" or "A ?"
        int fill = Xwindow::HiddenColour;
        if (chip[2] == 'D') fill = Xwindow::DataColour;
        if (chip[2] == 'V') fill = Xwindow::VirusColour;
        int text = linkTextColour(fill);

        int chipX = left + i * (chipWidth + gap);
        window.fillRectangle(chipX, top + 64, chipWidth, 26, fill);
        drawCentred(chipX + chipWidth / 2, top + 82, chip, text);
    }

    shown[player] = contents;
}

// Same shape as TextDisplay::update: player 1, the board, player 2. Each
// square is only drawn if it looks different from what is on screen.
void GraphicsDisplay::update() {
    int viewer = view->viewer(game);
    const Board &board = game.getBoard();

    drawInfo(0, 0, viewer);
    for (int row = 0; row < board.getRows(); ++row) {
        for (int col = 0; col < board.getCols(); ++col) {
            Look look = lookOf(row, col, viewer);
            int index = row * board.getCols() + col;
            if (look == drawn[index]) continue;   // unchanged: skip it
            drawCell(row, col, look);
            drawn[index] = look;
        }
    }
    drawInfo(1, InfoHeight + board.getRows() * CellSize, viewer);
}
