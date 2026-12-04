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

using namespace std;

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

int Link::moveDistance() const {
    if (boosted) return 2;
    return 1;
}

string Link::label() const {
    ostringstream oss;
    oss << type << strength;
    return oss.str();
}

string Link::displayFor(int viewer) const {
    if (viewer == owner || revealed) return label();
    return "?";
}

void Link::reveal() { revealed = true; }
void Link::hide() { revealed = false; }

void Link::polarize() {
    if (isData()) type = 'V';
    else type = 'D';
}

void Link::boost() { boosted = true; }

void Link::freeze(int turns) { frozenTurns = turns; }

void Link::tickTurn() {
    if (frozenTurns > 0) --frozenTurns;
}

char linkIdFor(int owner, int index) {
    char first = 'a';
    if (owner != 0) first = 'A';
    return static_cast<char>(first + index);
}

vector<LinkSpec> readLinkSpecs(istream &in) {
    vector<LinkSpec> specs;
    // seen[t][s] marks which links have appeared (t: 0 = D, 1 = V; s: 1-4).
    bool seen[2][5] = {};
    string token;

    while (in >> token) {
        if (token.size() != 2 || (token[0] != 'D' && token[0] != 'V') ||
            token[1] < '1' || token[1] > '4') {
            throw invalid_argument{"invalid link \"" + token +
                                        "\" (expected D1-D4 or V1-V4)"};
        }
        char type = token[0];
        int strength = token[1] - '0';
        int t = 0;
        if (type != 'D') t = 1;
        if (seen[t][strength]) {
            throw invalid_argument{"duplicate link \"" + token + "\""};
        }
        seen[t][strength] = true;
        specs.emplace_back(LinkSpec{type, strength});
    }

    if (specs.size() != LinksPerPlayer) {
        ostringstream msg;
        msg << "expected " << LinksPerPlayer << " links, got " << specs.size();
        throw invalid_argument{msg.str()};
    }
    return specs;
}

vector<LinkSpec> readLinkFile(const string &path) {
    ifstream file{path};
    if (!file) throw invalid_argument{"cannot open link file \"" + path + "\""};
    return readLinkSpecs(file);
}

vector<LinkSpec> randomLinkSpecs() {
    vector<LinkSpec> specs;
    for (int s = 1; s <= 4; ++s) {
        specs.emplace_back(LinkSpec{'V', s});
        specs.emplace_back(LinkSpec{'D', s});
    }

    // Game's constructor seeds rand() once per run.
    // Fisher-Yates shuffle: swap each slot with a random earlier-or-same slot.
    for (int i = specs.size() - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        swap(specs[i], specs[j]);
    }
    return specs;
}

vector<unique_ptr<Link>> createLinks(
    int owner, const vector<LinkSpec> &specs) {
    vector<unique_ptr<Link>> links;
    for (int i = 0; i < static_cast<int>(specs.size()); ++i) {
        links.emplace_back(make_unique<Link>(
            linkIdFor(owner, i), owner, specs[i].type, specs[i].strength));
    }
    return links;
}
