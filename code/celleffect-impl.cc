module celleffect;

CellEffect::CellEffect(int owner) : owner{owner} {}

CellEffect::~CellEffect() {}

int CellEffect::getOwner() const { return owner; }
