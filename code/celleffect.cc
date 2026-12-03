export module celleffect;

import link;

// Returned by onEnter when nobody downloads the link.
export inline constexpr int NoDownload = -1;

// CellEffect: Abstract effect on a cell (server port, firewall, ...).
// Each effect belongs to a player, so a player's effects can be cleared.
//
// uml.pdf has onEnter(Game&, Link&), but celleffect can't import game:
// Game imports Board -> Cell -> CellEffect, so that would be an import
// cycle. Instead onEnter says who should download the link, and Game does
// the download. (Update uml-final.pdf to match.)
export class CellEffect {
    int owner;   // index of the player this effect belongs to

  public:
    explicit CellEffect(int owner);
    virtual ~CellEffect();

    int getOwner() const;

    // Whether the given link may move onto this square.
    virtual bool canEnter(const Link &link) const = 0;

    // Called when link lands on this square, before any battle there.
    // Returns the index of the player who downloads link, or NoDownload
    // if the link stays in play.
    virtual int onEnter(Link &link) = 0;

    // Character shown on an empty square with this effect.
    virtual char symbol() const = 0;
};

CellEffect::~CellEffect() {}
