module serverporteffect;

ServerPortEffect::ServerPortEffect(int owner) : CellEffect{owner} {}

bool ServerPortEffect::canEnter(const Link &link) const {
    return link.getOwner() != getOwner();
}

char ServerPortEffect::symbol() const { return 'S'; }
