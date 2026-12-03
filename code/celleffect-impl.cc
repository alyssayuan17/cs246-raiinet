module celleffect;

CellEffect::CellEffect(int owner) : owner{owner} {}

int CellEffect::getOwner() const { return owner; }
