export module scanability;

import ability;

// ScanAbility: S - Scan: reveals an opponent link's type and strength.
// Placeholder class; interface to be filled in from uml.pdf.
export class ScanAbility : public Ability {
  public:
    ScanAbility() = default;
    ~ScanAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

ScanAbility::~ScanAbility() {}
