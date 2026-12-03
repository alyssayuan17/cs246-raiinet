export module serverporteffect;

import celleffect;
import link;

// ServerPortEffect: A player's server port. The owner's own links cannot
// enter it; an opponent link that enters is downloaded by the owner.
export class ServerPortEffect : public CellEffect {
  public:
    ~ServerPortEffect() override;
    explicit ServerPortEffect(int owner);

    bool canEnter(const Link &link) const override;
    int onEnter(Link &link) override;
    char symbol() const override;
};

ServerPortEffect::~ServerPortEffect() {}
