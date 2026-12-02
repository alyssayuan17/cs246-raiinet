module firewalleffect;

FirewallEffect::FirewallEffect(int owner) : CellEffect{owner} {}

bool FirewallEffect::canEnter(const Link &) const { return true; }

char FirewallEffect::symbol() const { return getOwner() == 0 ? 'm' : 'w'; }
