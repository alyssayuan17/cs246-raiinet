module cell;

import <memory>;
import <vector>;

using namespace std;

Link *Cell::getOccupant() const { return occupant; }

bool Cell::isEmpty() const { return occupant == nullptr; }

void Cell::setOccupant(Link *link) { occupant = link; }

void Cell::clearOccupant() { occupant = nullptr; }

void Cell::addEffect(unique_ptr<CellEffect> effect) {
    effects.emplace_back(move(effect));
}

void Cell::clearEffectsOf(int player) {
    for (auto it = effects.begin(); it != effects.end();) {
        if ((*it)->getOwner() == player) {
            it = effects.erase(it);   // erase returns the next element
        } else {
            ++it;
        }
    }
}

bool Cell::hasEffects() const { return effects.size() != 0; }

const vector<unique_ptr<CellEffect>> &Cell::getEffects() const {
    return effects;
}

bool Cell::canEnter(const Link &link) const {
    for (const auto &e : effects) {
        if (!e->canEnter(link)) return false;
    }
    return true;
}

char Cell::symbol() const {
    if (occupant) return occupant->getId();
    if (effects.size() != 0) return effects[0]->symbol();
    return '.';
}
