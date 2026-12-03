module player;

import <array>;
import <memory>;
import <vector>;
import <utility>;

Player::Player(int playerIndex, std::vector<std::unique_ptr<Link>> links,
               std::array<std::unique_ptr<Ability>, 5> abilities)
    : playerIndex{playerIndex}, links{std::move(links)}, abilities{std::move(abilities)} {
    for (int slot = 0; slot < static_cast<int>(this->abilities.size()); ++slot) {
        if (this->abilities[slot]) abilityCodes[slot] = this->abilities[slot]->code();
    }
}

int Player::getPlayerIndex() const { return playerIndex; }
int Player::getDownloadedData() const { return downloadedData; }
int Player::getDownloadedVirus() const { return downloadedVirus; }

Link *Player::findOwnedLink(char id) {
    for (auto &p : links) {
        if (p && p->getId() == id) return p.get();
    }

    return nullptr;
}

const Link *Player::findOwnedLink(char id) const {
    for (auto &p : links) {
        if (p && p->getId() == id) return p.get();
    }

    return nullptr;
}

char Player::abilityCode(int slot) const {
    if (slot < 0 || slot >= static_cast<int>(abilityCodes.size())) return '\0';
    return abilityCodes[slot];
}

bool Player::hasAbility(int slot) const {
    if (slot < 0 || slot >= static_cast<int>(abilities.size())) return false;
    return abilities[slot] != nullptr;
}

bool Player::useAbility(int slot, GameContext &game, AbilityArgs &args) {
    if (slot < 0 || slot >= static_cast<int>(abilities.size())) return false;
    if (!abilities[slot]) return false;

    bool ok = abilities[slot]->use(game, args);
    if (ok) abilities[slot].reset(); // consume slot if successful
    return ok;
}

void Player::recordDownload(const Link &link) {
    if (link.isData()) ++downloadedData;
    else ++downloadedVirus;
}
