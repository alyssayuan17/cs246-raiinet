export module hideability;

import ability;
import types;

// HideAbility: H - Hide: re-hides one of your revealed links.
export class HideAbility : public Ability {
  public:
    HideAbility() = default;
    ~HideAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

HideAbility::~HideAbility() {}
