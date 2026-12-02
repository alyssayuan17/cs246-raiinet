export module hideability;

import ability;

// HideAbility: H - Hide: re-hides one of your revealed links.
// Placeholder class; interface to be filled in from uml.pdf.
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
