module textdisplay;

import <iostream>;
import <memory>;
import <utility>;
import viewpoint;
import game;
import types;
import board;
import player;
import link;

using namespace std;

const int LinksPerLine = 4;

void printBorder(ostream &out, int width) {
    for (int col = 0; col < width; ++col) out.put('=');
    out << endl;
}

TextDisplay::TextDisplay(Game &game, unique_ptr<Viewpoint> view, ostream &out)
    : game{game}, view{std::move(view)}, out{out} {
    game.attach(this);
}

void TextDisplay::update() {
    int viewer = view->viewer(game);
    const Board &board = game.getBoard();

    printPlayer(0, viewer);
    printBorder(out, board.getCols());
    for (int row = 0; row < board.getRows(); ++row) {
        for (int col = 0; col < board.getCols(); ++col) {
            out << board.cellAt(Position{row, col}).symbol();
        }
        out << endl;
    }
    printBorder(out, board.getCols());
    printPlayer(1, viewer);
}

// ex
// Player 1:
// Downloaded: 0D, 0V
// Abilities: 5
// a: V1 b: D4 c: V3 d: V2
// e: D3 f: V4 g: D2 h: D1
void TextDisplay::printPlayer(int player, int viewer) const {
    const Player &owner = game.getPlayer(player);
    out << "Player " << player + 1 << ":" << endl;
    out << "Downloaded: " << owner.getDownloadedData() << "D, "
        << owner.getDownloadedVirus() << "V" << endl;
    out << "Abilities: " << game.abilitiesLeft(player) << endl;

    for (int i = 0; i < LinksPerPlayer; ++i) {
        // Player still owns its downloaded links, so this is never nullptr.
        const Link *link = owner.findOwnedLink(linkIdFor(player, i));
        out << link->getId() << ": " << link->displayFor(viewer);
        if (i % LinksPerLine == LinksPerLine - 1) {
            out << endl;
        } else {
            out << " ";
        }
    }
}
