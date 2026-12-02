export module ability;

import abilityargs;

export class Game;

export class Ability {
  public:
    virtual ~Ability() = default;

    bool use(Game &game, AbilityArgs &args);

    virtual char code() const = 0;

  protected:
    virtual bool validate(Game &game, AbilityArgs &args) = 0;
    virtual bool apply(Game &game, AbilityArgs &args) = 0;
};
