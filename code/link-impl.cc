module link;

import <string>;
import <vector>;
import <memory>;
import <iostream>;
import <fstream>;
import <sstream>;
import <stdexcept>;
import <utility>;
import <cstdlib>;
import <ctime>;

Link::Link(char id, int owner, char type, int strength)
    : id{id}, owner{owner}, type{type}, strength{strength} {}

char Link::getId() const { return id; }
int Link::getOwner() const { return owner; }
char Link::getType() const { return type; }
int Link::getStrength() const { return strength; }
bool Link::isData() const { return type == 'D'; }
bool Link::isVirus() const { return type == 'V'; }
bool Link::isRevealed() const { return revealed; }
bool Link::isBoosted() const { return boosted; }
bool Link::isFrozen() const { return frozenTurns > 0; }

int Link::moveDistance() const { return boosted ? 2 : 1; }

std::string Link::label() const {
    std::ostringstream oss;
    oss << type << strength;
    return oss.str();
}

std::string Link::displayFor(int viewer) const {
    if (viewer == owner || revealed) return label();
    return "?";
}

void Link::reveal() { revealed = true; }
void Link::hide() { revealed = false; }

void Link::polarize() { type = isData() ? 'V' : 'D'; }

void Link::boost() { boosted = true; }

void Link::freeze(int turns) { frozenTurns = turns; }

void Link::tickTurn() {
    if (frozenTurns > 0) --frozenTurns;
}

char linkIdFor(int owner, int index) {
    return static_cast<char>((owner == 0 ? 'a' : 'A') + index);
}

std::vector<LinkSpec> readLinkSpecs(std::istream &in) {
    std::vector<LinkSpec> specs;
    // seen[t][s] marks which links have appeared (t: 0 = D, 1 = V; s: 1-4).
    bool seen[2][5] = {};
    std::string token;

    while (in >> token) {
        if (token.size() != 2 || (token[0] != 'D' && token[0] != 'V') ||
            token[1] < '1' || token[1] > '4') {
            throw std::invalid_argument{"invalid link \"" + token +
                                        "\" (expected D1-D4 or V1-V4)"};
        }
        char type = token[0];
        int strength = token[1] - '0';
        int t = type == 'D' ? 0 : 1;
        if (seen[t][strength]) {
            throw std::invalid_argument{"duplicate link \"" + token + "\""};
        }
        seen[t][strength] = true;
        specs.push_back(LinkSpec{type, strength});
    }

    if (specs.size() != LinksPerPlayer) {
        std::ostringstream msg;
        msg << "expected " << LinksPerPlayer << " links, got " << specs.size();
        throw std::invalid_argument{msg.str()};
    }
    return specs;
}

std::vector<LinkSpec> readLinkFile(const std::string &path) {
    std::ifstream file{path};
    if (!file) throw std::invalid_argument{"cannot open link file \"" + path + "\""};
    return readLinkSpecs(file);
}

std::vector<LinkSpec> randomLinkSpecs() {
    std::vector<LinkSpec> specs;
    for (int s = 1; s <= 4; ++s) {
        specs.push_back(LinkSpec{'V', s});
        specs.push_back(LinkSpec{'D', s});
    }

    // Seed once per run so each game gets a different order.
    static bool seeded = false;
    if (!seeded) {
        std::srand(std::time(nullptr));
        seeded = true;
    }

    // Fisher-Yates shuffle: swap each slot with a random earlier-or-same slot.
    for (int i = specs.size() - 1; i > 0; --i) {
        int j = std::rand() % (i + 1);
        std::swap(specs[i], specs[j]);
    }
    return specs;
}

std::vector<std::unique_ptr<Link>> createLinks(
    int owner, const std::vector<LinkSpec> &specs) {
    std::vector<std::unique_ptr<Link>> links;
    for (int i = 0; i < static_cast<int>(specs.size()); ++i) {
        links.push_back(std::make_unique<Link>(
            linkIdFor(owner, i), owner, specs[i].type, specs[i].strength));
    }
    return links;
}
