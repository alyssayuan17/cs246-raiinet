export module firewalleffect;

import celleffect;
import link;

// FirewallEffect: A firewall placed by a player. Any link may enter; an
// opposing link that lands on it is revealed and, if a virus, downloaded
// by its owner. The firewall owner's links are unaffected.
export class FirewallEffect : public CellEffect {
  public:
    ~FirewallEffect() override;
    explicit FirewallEffect(int owner);

    bool canEnter(const Link &link) const override;
    int onEnter(Link &link) override;
    char symbol() const override;   // 'm' for player 1, 'w' for player 2
};

FirewallEffect::~FirewallEffect() {}
