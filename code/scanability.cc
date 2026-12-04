export module scanability;

import ability;
import types;

// ScanAbility: S - Scan: reveals an opponent link's type and strength.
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
