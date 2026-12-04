export module downloadability;

import ability;
import types;

// DownloadAbility: D - Download: immediately downloads an opponent's link.
export class DownloadAbility : public Ability {
  public:
    DownloadAbility() = default;
    ~DownloadAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

DownloadAbility::~DownloadAbility() {}
