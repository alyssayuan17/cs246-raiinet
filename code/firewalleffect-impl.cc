module firewalleffect;

import celleffect;

FirewallEffect::FirewallEffect(int owner) : CellEffect{owner} {}

bool FirewallEffect::canEnter(const Link &) const { return true; }

int FirewallEffect::onEnter(Link &link) {
    if (link.getOwner() == getOwner()) return NoDownload;
    link.reveal();
    if (link.isVirus()) return link.getOwner();   // owner downloads own virus
    return NoDownload;
}

char FirewallEffect::symbol() const {
    if (getOwner() == 0) return 'm';
    return 'w';
}
