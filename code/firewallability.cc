export module firewallability;

import ability;

// FirewallAbility: F - Firewall: places a firewall on an empty non-port square.
// Placeholder class; interface to be filled in from uml.pdf.
export class FirewallAbility : public Ability {
  public:
    FirewallAbility() = default;
    ~FirewallAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

FirewallAbility::~FirewallAbility() {}
