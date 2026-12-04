module board;

import <vector>;
import <memory>;
import <stdexcept>;

import celleffect;
import serverporteffect;

using namespace std;

Board::Board() : rows{DefaultSize}, cols{DefaultSize} {
    for (int r = 0; r < rows; ++r) {
        cells.emplace_back(vector<Cell>{});
        for (int c = 0; c < cols; ++c) cells[r].emplace_back(Cell{});
    }

    // Server ports: the middle two squares of each player's home row.
    int left = cols / 2 - 1;
    int right = cols / 2;
    cells[0][left].addEffect(make_unique<ServerPortEffect>(0));
    cells[0][right].addEffect(make_unique<ServerPortEffect>(0));
    cells[rows - 1][left].addEffect(make_unique<ServerPortEffect>(1));
    cells[rows - 1][right].addEffect(make_unique<ServerPortEffect>(1));
}

int Board::getRows() const { return rows; }

int Board::getCols() const { return cols; }

bool Board::isOnBoard(Position pos) const {
    return pos.row >= 0 && pos.row < rows && pos.col >= 0 && pos.col < cols;
}

// The middle two squares of the top and bottom rows, as set up in Board().
bool Board::isServerPort(Position pos) const {
    bool homeRow = pos.row == 0 || pos.row == rows - 1;
    bool middle = pos.col == cols / 2 - 1 || pos.col == cols / 2;
    return homeRow && middle;
}

bool Board::isExitFor(Position pos, int player) const {
    if (pos.col < 0 || pos.col >= cols) return false;
    // >= and < rather than ==, so a boosted link that moves two squares
    // from the last row still leaves the board.
    if (player == 0) return pos.row >= rows;   // off the bottom edge
    return pos.row < 0;                        // off the top edge
}

Cell &Board::cellAt(Position pos) {
    if (!isOnBoard(pos)) throw out_of_range{"position is off the board"};
    return cells[pos.row][pos.col];
}

const Cell &Board::cellAt(Position pos) const {
    if (!isOnBoard(pos)) throw out_of_range{"position is off the board"};
    return cells[pos.row][pos.col];
}

void Board::placeLink(Link *link, Position pos) {
    Cell &cell = cellAt(pos);
    if (!cell.isEmpty()) throw invalid_argument{"cell is already occupied"};
    cell.setOccupant(link);
}

Link *Board::removeLink(Position pos) {
    Cell &cell = cellAt(pos);
    Link *link = cell.getOccupant();
    cell.clearOccupant();
    return link;
}

bool Board::find(const Link &link, Position &pos) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (cells[r][c].getOccupant() == &link) {
                pos = Position{r, c};
                return true;
            }
        }
    }
    return false;
}

Position Board::startPosition(int player, int index) const {
    int homeRow = 0;
    int innerRow = 1;
    if (player != 0) {
        homeRow = rows - 1;
        innerRow = rows - 2;
    }
    if (index == cols / 2 - 1 || index == cols / 2) {
        return Position{innerRow, index};
    }
    return Position{homeRow, index};
}

void Board::placeStartingLinks(int player, const vector<Link *> &links) {
    for (int i = 0; i < static_cast<int>(links.size()); ++i) {
        placeLink(links[i], startPosition(player, i));
    }
}

void Board::clearPlayer(int player) {
    for (auto &row : cells) {
        for (auto &cell : row) {
            cell.clearEffectsOf(player);
            Link *occupant = cell.getOccupant();
            if (occupant && occupant->getOwner() == player) cell.clearOccupant();
        }
    }
}
