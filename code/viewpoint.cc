export module viewpoint;

import game;

// Viewpoint returns which player's pov a display shows
export class Viewpoint {
  public:
    virtual ~Viewpoint();
    virtual int viewer(const Game &game) const = 0;
};

Viewpoint::~Viewpoint() {}
