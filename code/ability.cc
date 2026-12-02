export module ability;

export import abilityargs;

// Abilities operate on an abstract game context.
//
// Note: We intentionally do not import the concrete `game` module here to
// avoid cyclic module dependencies (Game -> Player -> Ability -> Game).
export class GameContext {
  public:
    virtual ~GameContext() = default;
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
