module game;

import <iostream>; // TODO: remove with the [stub] lines. Game should not print.
import <string>;
import <vector>;
import <memory>;
import types;
import options;
import board;
import cell;
import celleffect;
import player;
import link;

using namespace std;

// Each player's links come from their -link file, or a random order if
// none was given.
// main relies on: throws invalid_argument if setup fails, e.g. a bad link file.
// TODO (Alyssa): build ability cards from options.abilities and pass them
// to Player once her Player is merged.
Game::Game(const Options &options) {
    for (int p = 0; p < static_cast<int>(options.linkFiles.size()); ++p) {
        vector<LinkSpec> specs = options.linkFiles[p] == ""
                                     ? randomLinkSpecs()
                                     : readLinkFile(options.linkFiles[p]);
        vector<unique_ptr<Link>> links = createLinks(p, specs);

        vector<Link *> onBoard;   // non-owning, for placing on the board
        for (auto &link : links) onBoard.push_back(link.get());
        board.placeStartingLinks(p, onBoard);

        // std:: needed: inside Game, plain move() means Game::move.
        players.push_back(make_unique<Player>(p, std::move(links)));
    }
}

Game::~Game() {}

// One step in dir, as {row change, col change}. North is up for both
// players (row 0 is the top).
Position stepFor(Direction dir) {
    if (dir == Direction::Up) return Position{-1, 0};
    if (dir == Direction::Down) return Position{1, 0};
    if (dir == Direction::Left) return Position{0, -1};
    return Position{0, 1};
}

// Controller relies on: returns false if the move is illegal and the turn
// does not end.
bool Game::move(char id, Direction dir) {
    if (isOver()) return false;

    // Must be one of the current player's links that is still on the board.
    Link *link = players[current]->findOwnedLink(id);
    if (!link) return false;
    Position from;
    if (!board.find(*link, from)) return false;   // already downloaded
    if (link->isFrozen()) return false;

    // A boosted link jumps straight to the square two away.
    Position step = stepFor(dir);
    int distance = link->moveDistance();
    Position to{from.row + step.row * distance, from.col + step.col * distance};

    // Off the opponent's edge: the mover downloads their own link.
    if (board.isExitFor(to, current)) {
        download(current, *link);
        endTurn();
        return true;
    }

    // Any other edge, a square holding one of your own links, and your own
    // server ports are illegal.
    if (!board.isOnBoard(to)) return false;
    Cell &dest = board.cellAt(to);
    Link *defender = dest.getOccupant();
    if (defender && defender->getOwner() == current) return false;
    if (!dest.canEnter(*link)) return false;

    // The move is legal from here on.
    board.removeLink(from);

    // Square effects come first: a server port downloads the link, and an
    // opponent's firewall reveals it and downloads it if it is a virus.
    // The firewall applies before any battle on its square.
    for (auto &effect : dest.getEffects()) {
        int by = effect->onEnter(*link);
        if (by != NoDownload) {
            download(by, *link);
            endTurn();
            return true;
        }
    }

    // Battle: both links are revealed; the higher strength wins and the
    // initiator wins ties. The winner downloads the loser.
    if (defender) {
        link->reveal();
        defender->reveal();
        if (link->getStrength() >= defender->getStrength()) {
            download(current, *defender);   // frees the square
        } else {
            download(defender->getOwner(), *link);
            endTurn();
            return true;
        }
    }

    board.placeLink(link, to);
    endTurn();
    return true;
}

void Game::download(int by, Link &link) {
    Position pos;
    if (board.find(link, pos)) board.removeLink(pos);
    link.reveal();
    players[by]->recordDownload(link);

    // Four data wins; four viruses loses (the other player wins).
    if (winnerIndex != -1) return;
    if (players[by]->getDownloadedData() >= 4) {
        winnerIndex = by;
    } else if (players[by]->getDownloadedVirus() >= 4) {
        winnerIndex = (by + 1) % players.size();
    }
}

// Counts down freezes on the mover's links (Ice lasts for the owner's
// turns), then passes the turn on.
// The displays redraw after every move.
void Game::endTurn() {
    for (int i = 0; i < LinksPerPlayer; ++i) {
        Link *link = players[current]->findOwnedLink(linkIdFor(current, i));
        if (link) link->tickTurn();
    }
    current = (current + 1) % players.size();
    notify();
}

// PLACEHOLDER - expected to change. Owner: Alyssa (abilities).
// TODO: call use() on the current player's card, allow one ability per turn.
// Controller relies on: slot is 1 to 5; returns false if the card cannot be used.
bool Game::useAbility(int slot, const AbilityArgs &args) {
    cout << "[stub] ability " << slot;
    if (args.hasLink) cout << " link " << args.link;
    if (args.hasPos) cout << " square " << args.pos.row << " " << args.pos.col;
    cout << endl;
    return true;
}

// PLACEHOLDER - expected to change. Owner: Alyssa (abilities command).
// TODO: return the name of the current player's card.
// Controller relies on: slot is 1 to 5; the name is ready to print.
string Game::abilityName(int slot) const {
    return "[stub] ability";
}

// PLACEHOLDER - expected to change. Owner: Alyssa (abilities command).
// TODO: check the current player's card.
// Controller relies on: slot is 1 to 5; true if the card has been used.
bool Game::abilityUsed(int slot) const {
    return false;
}

// Controller relies on: every attached display is redrawn.
void Game::redraw() {
    notify();
}

// Controller relies on: true as soon as the game has been won.
bool Game::isOver() const { return winnerIndex != -1; }

// Controller relies on: 0 (player 1) or 1 (player 2) when isOver() is true,
// and -1 otherwise. Same numbering as Link::getOwner().
int Game::winner() const { return winnerIndex; }

int Game::currentPlayer() const { return current; }

int Game::playerCount() const { return players.size(); }

const Board &Game::getBoard() const { return board; }

const Player &Game::getPlayer(int index) const { return *players[index]; }

// PLACEHOLDER - expected to change. Owner: Alyssa (abilities).
// TODO: count this player's unused cards once Player has them.
// Displays rely on: a count from 0 to 5.
int Game::abilitiesLeft(int player) const {
    return AbilitiesPerPlayer;
}
