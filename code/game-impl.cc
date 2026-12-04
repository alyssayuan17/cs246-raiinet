module game;

import <string>;
import <vector>;
import <memory>;
import <utility>;
import <cstdlib>;
import <ctime>;

import ability;
import abilityfactory;
import types;
import options;
import board;
import cell;
import celleffect;
import firewalleffect;
import player;
import link;

using namespace std;

// Builds player index's abilities and links from the command-line options.
// Not exported, so only this file can call it.
Player makePlayer(int index, const Options &options) {
    const auto &order = options.abilities.at(index);
    checkAbilityOrder(order, KnownAbilities);
    AbilityFactory factory;
    vector<unique_ptr<Ability>> abilities;
    for (int slot = 0; slot < AbilitiesPerPlayer; ++slot) {
        abilities.emplace_back(factory.create(order[slot]));
    }

    const auto &path = options.linkFiles.at(index);
    vector<LinkSpec> specs;
    if (path.size() == 0) specs = randomLinkSpecs();
    else specs = readLinkFile(path);
    return Player{index, createLinks(index, specs), std::move(abilities)};
}

Game::Game(const Options &options) {
    // Seed once per run, before either player's links can be shuffled,
    // so each game gets a different random order.
    srand(time(nullptr));
    players.emplace_back(makePlayer(0, options));
    players.emplace_back(makePlayer(1, options));
    for (auto &player : players) {
        const int index = player.getPlayerIndex();
        vector<Link *> startingLinks;
        for (int i = 0; i < LinksPerPlayer; ++i) {
            startingLinks.emplace_back(player.findOwnedLink(linkIdFor(index, i)));
        }
        board.placeStartingLinks(index, startingLinks);
    }
}

Game::~Game() {}

// One step in dir, as {row change, col change}. North is up for both
// players (row 0 is the top).
Position stepFor(int dir) {
    if (dir == Direction::Up) return Position{-1, 0};
    if (dir == Direction::Down) return Position{1, 0};
    if (dir == Direction::Left) return Position{0, -1};
    return Position{0, 1};
}

bool Game::getLegalMove(const Link &link, int dir,
                        Position &from, Position &to) const {
    if (dir < Direction::Up || dir > Direction::Right) return false;
    if (link.isFrozen() || !board.find(link, from)) return false;

    Position step = stepFor(dir);
    int distance = link.moveDistance();
    to = Position{from.row + step.row * distance, from.col + step.col * distance};

    int owner = link.getOwner();
    if (board.isExitFor(to, owner)) return true;
    if (!board.isOnBoard(to)) return false;

    const Cell &destination = board.cellAt(to);
    const Link *occupant = destination.getOccupant();
    if (occupant && occupant->getOwner() == owner) return false;
    return destination.canEnter(link);
}

bool Game::hasMoveWithout(const Link &excluded) const {
    int owner = excluded.getOwner();
    const int directions[] = {
        Direction::Up, Direction::Down, Direction::Left, Direction::Right
    };

    for (int i = 0; i < LinksPerPlayer; ++i) {
        const Link *link = players[owner].findOwnedLink(linkIdFor(owner, i));
        if (!link || link == &excluded) continue;

        for (int dir : directions) {
            Position from;
            Position to;
            if (getLegalMove(*link, dir, from, to)) return true;
        }
    }
    return false;
}

// Return true if an effect downloaded the link before it could occupy the cell.
bool Game::applyLandingEffects(Link &link, const Cell &destination) {
    for (const auto &effect : destination.getEffects()) {
        int by = effect->onEnter(link);
        if (by != NoDownload) {
            download(by, link);
            return true;
        }
    }
    return false;
}

// Controller relies on: returns false if the move is illegal and the turn
// does not end.
bool Game::move(char id, int dir) {
    if (isOver()) return false;

    Link *link = players[current].findOwnedLink(id);
    if (!link) return false;

    Position from;
    Position to;
    if (!getLegalMove(*link, dir, from, to)) return false;

    if (board.isExitFor(to, current)) {
        download(current, *link);
        endTurn();
        return true;
    }

    Cell &dest = board.cellAt(to);
    Link *defender = dest.getOccupant();
    board.removeLink(from);

    if (applyLandingEffects(*link, dest)) {
        endTurn();
        return true;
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
    players[by].recordDownload(link);

    // Four data wins; four viruses loses (the other player wins).
    if (winnerIndex != -1) return;
    if (players[by].getDownloadedData() >= 4) {
        winnerIndex = by;
    } else if (players[by].getDownloadedVirus() >= 4) {
        winnerIndex = (by + 1) % players.size();
    }
}

// Counts down freezes on the mover's links (Ice lasts for the owner's
// turns), then passes the turn on.
// The displays redraw after every move.
void Game::endTurn() {
    for (int i = 0; i < LinksPerPlayer; ++i) {
        Link *link = players[current].findOwnedLink(linkIdFor(current, i));
        if (link) link->tickTurn();
    }
    current = (current + 1) % players.size();
    abilityUsedThisTurn = false;
    notify();
}

Link *Game::findLinkById(char id) {
    for (auto &player : players) {
        auto *link = player.findOwnedLink(id);
        Position pos;
        if (link && board.find(*link, pos)) return link;
    }
    return nullptr;
}

// The spec: any empty square other than the server ports. A square that
// already has a firewall is also refused, so firewalls don't stack.
bool Game::canPlaceFirewall(Position pos) const {
    if (!board.isOnBoard(pos)) return false;
    const Cell &cell = board.cellAt(pos);
    return cell.isEmpty() && !cell.hasEffects();
}

void Game::placeFirewall(Position pos) {
    board.cellAt(pos).addEffect(make_unique<FirewallEffect>(current));
}

bool Game::teleportLink(char id, Position destination) {
    Link *link = players[current].findOwnedLink(id);
    if (!link || link->isFrozen()) return false;

    Position source;
    if (!board.find(*link, source) || !board.isOnBoard(destination)) return false;

    int opponentBackRow = 0;
    if (current == 0) opponentBackRow = board.getRows() - 1;
    if (destination.row == opponentBackRow) return false;

    const Cell &cell = board.cellAt(destination);
    if (!cell.isEmpty() || board.isServerPort(destination)) return false;

    board.removeLink(source);
    if (!applyLandingEffects(*link, cell)) {
        board.placeLink(link, destination);
    }
    return true;
}

bool Game::useAbility(int slot, const AbilityArgs &args) {
    if (isOver() || slot < 1 || slot > AbilitiesPerPlayer || abilityUsedThisTurn) return false;
    AbilityArgs target = args;
    abilityUsedThisTurn = players[current].useAbility(slot - 1, *this, target);
    if (abilityUsedThisTurn) notify();
    return abilityUsedThisTurn;
}

string Game::abilityName(int slot) const {
    if (slot < 1 || slot > AbilitiesPerPlayer) return "";
    char code = players[current].abilityCode(slot - 1);
    if (code == 'L') return "Link Boost";
    if (code == 'F') return "Firewall";
    if (code == 'D') return "Download";
    if (code == 'S') return "Scan";
    if (code == 'P') return "Polarize";
    if (code == 'H') return "Hide";
    if (code == 'I') return "Ice";
    if (code == 'T') return "Teleport";
    return "";
}

bool Game::abilityUsed(int slot) const {
    return slot >= 1 && slot <= AbilitiesPerPlayer &&
           !players[current].hasAbility(slot - 1);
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

const Player &Game::getPlayer(int index) const { return players[index]; }

int Game::abilitiesLeft(int player) const {
    const auto &owner = players[player];
    int remaining = 0;
    for (int slot = 0; slot < AbilitiesPerPlayer; ++slot) {
        if (owner.hasAbility(slot)) ++remaining;
    }
    return remaining;
}
