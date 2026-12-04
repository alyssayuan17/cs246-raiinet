export module iceability;

import ability;
import types;

// IceAbility: I - Ice: freezes an opponent link for its owner's next two turns.
export class IceAbility : public Ability {
  public:
    IceAbility() = default;
    ~IceAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

IceAbility::~IceAbility() {}
