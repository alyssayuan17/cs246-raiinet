export module game;

import subject;

// Game: Model: owns board and players, enforces rules, notifies displays.
// Placeholder class; interface to be filled in from uml.pdf.
export class Game : public Subject {
  public:
    Game();
    ~Game() override;
};
