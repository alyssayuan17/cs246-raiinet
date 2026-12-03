module game;

import <iostream>; // TODO: remove with the [stub] lines. Game should not print.
import <string>;
import <utility>;
import <array>;
import <memory>;
import link;
import player;
import ability;
import abilityfactory;
import types;
import options;

using namespace std;

namespace {
Player makePlayer(int index, const Options &options) {
    const auto &order = options.abilities.at(index);
    checkAbilityOrder(order, KnownAbilities);
    AbilityFactory factory;
    array<unique_ptr<Ability>, AbilitiesPerPlayer> abilities;
    for (int slot = 0; slot < AbilitiesPerPlayer; ++slot) {
        abilities[slot] = factory.create(order[slot]);
    }

    const auto &path = options.linkFiles.at(index);
    auto specs = path.empty() ? randomLinkSpecs() : readLinkFile(path);
    return Player{index, createLinks(index, specs), std::move(abilities)};
}
}

Game::Game(const Options &options)
    : players{makePlayer(0, options), makePlayer(1, options)} {}

Game::~Game() {}

// PLACEHOLDER - expected to change. Owner: Michelle (movement).
// TODO: move the link, resolve ports/firewalls/battles, end the turn, notify().
// Controller relies on: returns false if the move is illegal and the turn does not end.
bool Game::move(char id, Direction dir) {
    cout << "[stub] move " << id << " direction " << static_cast<int>(dir) << endl;
    current = 1 - current;
    abilityUsedThisTurn = false;
    return true;
}

int Game::currentPlayerIndex() const { return current; }

Link *Game::findLinkById(char id) {
    if (auto *link = players[0].findOwnedLink(id)) return link;
    return players[1].findOwnedLink(id);
}

bool Game::useAbility(int slot, const AbilityArgs &args) {
    if (slot < 1 || slot > AbilitiesPerPlayer || abilityUsedThisTurn) return false;
    AbilityArgs target = args;
    abilityUsedThisTurn = players[current].useAbility(slot - 1, *this, target);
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
