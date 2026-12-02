module game;

import <iostream>; // TODO: remove with the [stub] lines. Game should not print.
import <string>;
import types;
import options;

using namespace std;

// PLACEHOLDER - expected to change. Owner: Michelle (setup).
// TODO: create both players' links from options.linkFiles (readLinkFile, or
// randomLinkSpecs when ""), place them, and build ability cards from
// options.abilities.
// main relies on: throws std::invalid_argument if setup fails, e.g. a bad
// link file.
Game::Game(const Options &options) {}

Game::~Game() {}

// PLACEHOLDER - expected to change. Owner: Michelle (movement).
// TODO: move the link, resolve ports/firewalls/battles, end the turn, notify().
// Controller relies on: returns false if the move is illegal and the turn does not end.
bool Game::move(char id, Direction dir) {
    cout << "[stub] move " << id << " direction " << static_cast<int>(dir) << endl;
    return true;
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

// PLACEHOLDER - expected to change. Owner: Karen (displays).
// TODO: replace body with notify() once Subject has it.
// Controller relies on: every attached display is redrawn.
void Game::redraw() {
    cout << "[stub] board" << endl;
}

// PLACEHOLDER - expected to change. Owner: Michelle and Alyssa (win/loss).
// TODO: check for four data, or four viruses, downloaded.
// Controller relies on: true as soon as the game has been won.
bool Game::isOver() const {
    return false;
}

// PLACEHOLDER - expected to change. Owner: Michelle and Alyssa (win/loss).
// TODO: return the winning player's index.
// Controller relies on: 0 (player 1) or 1 (player 2) when isOver() is true,
// and -1 otherwise. Same numbering as Link::getOwner().
int Game::winner() const {
    return -1;
}
