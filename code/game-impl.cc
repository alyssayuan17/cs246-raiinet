module game;

import <iostream>; // TODO: remove with the [stub] lines. Game should not print.
import <string>;
import <vector>;
import <memory>;
import <utility>;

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
        abilities.push_back(factory.create(order[slot]));
    }

    const auto &path = options.linkFiles.at(index);
    auto specs = path.empty() ? randomLinkSpecs() : readLinkFile(path);
    return Player{index, createLinks(index, specs), std::move(abilities)};
}

Game::Game(const Options &options) {
    players.push_back(makePlayer(0, options));
    players.push_back(makePlayer(1, options));
    for (auto &player : players) {
        const int index = player.getPlayerIndex();
        vector<Link *> startingLinks;
        for (int i = 0; i < LinksPerPlayer; ++i) {
            startingLinks.push_back(player.findOwnedLink(linkIdFor(index, i)));
        }
        board.placeStartingLinks(index, startingLinks);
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
    Link *link = players[current].findOwnedLink(id);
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
    if (!board.find(*link, source)) return false;

    if (!board.isOnBoard(destination)) return false;

    const Cell &cell = board.cellAt(destination);
    if (!cell.isEmpty() || cell.hasEffects()) return false;

    board.removeLink(source);
    board.placeLink(link, destination);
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
    if (slot < 1 || slot > AbilitiesPerPlayer) return {};
    switch (players[current].abilityCode(slot - 1)) {
        case 'L': return "Link Boost";
        case 'F': return "Firewall";
        case 'D': return "Download";
        case 'S': return "Scan";
        case 'P': return "Polarize";
        case 'H': return "Hide";
        case 'I': return "Ice";
        case 'T': return "Teleport";
        default: return {};
    }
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
