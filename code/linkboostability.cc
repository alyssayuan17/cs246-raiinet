export module linkboostability;

import ability;

// LinkBoostAbility: L - Link Boost: an owned link moves two squares per move.
// Placeholder class; interface to be filled in from uml.pdf.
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
