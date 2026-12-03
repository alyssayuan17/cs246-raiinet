export module cell;

import <memory>;
import <vector>;

import link;
import celleffect;

// Cell: One board square; holds its occupant link and its cell effects.
// The Cell owns its effects; the occupant is a non-owning pointer (links
// are owned by their Player).
export class Cell {
    Link *occupant = nullptr;
    std::vector<std::unique_ptr<CellEffect>> effects;

  public:
    Link *getOccupant() const;
    bool isEmpty() const;               // true if no link is on this cell
    void setOccupant(Link *link);
    void clearOccupant();

    void addEffect(std::unique_ptr<CellEffect> effect);
    void clearEffectsOf(int player);    // removes every effect owned by player
    bool hasEffects() const;
    const std::vector<std::unique_ptr<CellEffect>> &getEffects() const;

    // True if every effect on this cell allows the link to enter.
    bool canEnter(const Link &link) const;

    // Character for the text display: the occupant's ID, otherwise the
    // first effect's symbol, otherwise '.'.
    char symbol() const;
};
