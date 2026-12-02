export module polarizeability;

import ability;

// PolarizeAbility: P - Polarize: swaps a link between data and virus.
// Placeholder class; interface to be filled in from uml.pdf.
export class PolarizeAbility : public Ability {
  public:
    PolarizeAbility() = default;
    ~PolarizeAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

PolarizeAbility::~PolarizeAbility() {}
