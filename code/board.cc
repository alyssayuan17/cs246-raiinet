export module board;

import <vector>;

// Position is defined once in types.cc, since AbilityArgs needs it too.
// Files that use Position import types themselves.
import types;
import link;
import cell;

// Board: The grid of cells; knows which squares exist and which are exits.
//
// Player 0 (player 1) starts on the top rows and exits off the bottom edge;
// player 1 (player 2) starts on the bottom rows and exits off the top edge.
export class Board {
    int rows;
    int cols;
    std::vector<std::vector<Cell>> cells;   // cells[row][col]

  public:
    inline static const int DefaultSize = 8;

    // Builds an empty 8x8 board with both players' server ports.
    Board();

    int getRows() const;
    int getCols() const;

    bool isOnBoard(Position pos) const;

    // True if pos is one of either player's server ports.
    bool isServerPort(Position pos) const;

    // True if pos is past the edge that the given player may move links
    // off of (the edge the opponent's links started on).
    bool isExitFor(Position pos, int player) const;

    // Throws std::out_of_range if pos is not on the board.
    Cell &cellAt(Position pos);
    const Cell &cellAt(Position pos) const;

    // Puts link on pos. Throws std::out_of_range if pos is off the board,
    // std::invalid_argument if the cell is already occupied.
    void placeLink(Link *link, Position pos);

    // Removes and returns the link at pos (nullptr if the cell was empty).
    Link *removeLink(Position pos);

    // If the link is on the board, stores its square in pos and returns
    // true; otherwise returns false and leaves pos unchanged.
    bool find(const Link &link, Position &pos) const;

    // Starting square for a player's index-th link (a = 0, ..., h = 7).
    // Links that would land on a server port go one row further in.
    Position startPosition(int player, int index) const;

    // Places links[i] at startPosition(player, i) for each i.
    void placeStartingLinks(int player, const std::vector<Link *> &links);

    // Removes the player's links and effects (firewalls, server ports).
    void clearPlayer(int player);
};
