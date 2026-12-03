export module iceability;

import ability;

// IceAbility: I - Ice: freezes an opponent link for its owner's next two turns.
// Placeholder class; interface to be filled in from uml.pdf.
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
