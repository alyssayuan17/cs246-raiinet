export module serverporteffect;

import celleffect;
import link;

// ServerPortEffect: A player's server port. The owner's own links cannot
// enter it; an opponent link that enters is downloaded by the owner
// (download handled in onEnter once Game exists).
export class ServerPortEffect : public CellEffect {
  public:
    explicit ServerPortEffect(int owner);

    bool canEnter(const Link &link) const override;
    char symbol() const override;
};
