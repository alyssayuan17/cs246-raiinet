export module linkboostability;

import ability;
import types;

// LinkBoostAbility: L - Link Boost: an owned link moves two squares per move.
export class LinkBoostAbility : public Ability {
  public:
    LinkBoostAbility() = default;
    ~LinkBoostAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

LinkBoostAbility::~LinkBoostAbility() {}
