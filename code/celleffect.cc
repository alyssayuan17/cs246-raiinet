export module celleffect;

import link;

// CellEffect: Abstract effect on a cell (server port, firewall, ...).
// Each effect belongs to a player, so a player's effects can be cleared.
//
// TODO: onEnter(Game&, Link&) from the UML. It can't be declared here yet
// because Game imports Board -> Cell -> CellEffect, which would be an
// import cycle; it needs a module restructure (e.g. partitions) first.
export class CellEffect {
    int owner;   // index of the player this effect belongs to

  public:
    explicit CellEffect(int owner);
    virtual ~CellEffect();

    int getOwner() const;

    // Whether the given link may move onto this square.
    virtual bool canEnter(const Link &link) const = 0;

    // Character shown on an empty square with this effect.
    virtual char symbol() const = 0;
};
