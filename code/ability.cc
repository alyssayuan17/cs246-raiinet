export module ability;

export import types;

import link;

// Abilities operate on an abstract game context.
//
// Note: We intentionally do not import the concrete `game` module here to
// avoid cyclic module dependencies (Game -> Player -> Ability -> Game).
export class GameContext {
  public:
    virtual ~GameContext();

    virtual int currentPlayerIndex() const = 0;
    virtual Link *findLinkById(char id) = 0;
    virtual void download(int by, Link &link) = 0;

    // Firewall: true if pos is on the board, has no link on it, and has no
    // server port or firewall already.
    virtual bool canPlaceFirewall(Position pos) const = 0;
    // Puts a firewall owned by the current player on pos.
    virtual void placeFirewall(Position pos) = 0;

    virtual bool hasMoveWithout(const Link &excluded) const = 0;

    virtual bool teleportLink(char id, Position destination) = 0;
};

export class Ability {
  public:
    virtual ~Ability();

    bool use(GameContext &game, AbilityArgs &args);

    virtual char code() const = 0;

  protected:
    virtual bool validate(GameContext &game, AbilityArgs &args) = 0;
    virtual bool apply(GameContext &game, AbilityArgs &args) = 0;
};

// Keep the key function in the primary module interface so GCC reliably emits
// the vtable/typeinfo under -fmodules-ts.
Ability::~Ability() {}
GameContext::~GameContext() {}
