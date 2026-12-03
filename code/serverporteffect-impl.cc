module serverporteffect;

ServerPortEffect::ServerPortEffect(int owner) : CellEffect{owner} {}

bool ServerPortEffect::canEnter(const Link &link) const {
    return link.getOwner() != getOwner();
}

// Only opponent links get here (canEnter keeps the owner's links out), and
// the port's owner downloads them.
int ServerPortEffect::onEnter(Link &) { return getOwner(); }

char ServerPortEffect::symbol() const { return 'S'; }
