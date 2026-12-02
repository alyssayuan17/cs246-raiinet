export module firewalleffect;

import celleffect;
import link;

// FirewallEffect: A firewall placed by a player. Any link may enter; an
// opposing link that passes through is revealed and, if a virus,
// downloaded by its owner (handled in onEnter once Game exists).
export class FirewallEffect : public CellEffect {
  public:
    explicit FirewallEffect(int owner);

    bool canEnter(const Link &link) const override;
    char symbol() const override;   // 'm' for player 1, 'w' for player 2
};
