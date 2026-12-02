export module game;

import <string>;
import subject;
import types;
import options;

// Game: Model: owns board and players, enforces rules, notifies displays.
// PLACEHOLDER - expected to change. Method bodies in game-impl.cc are stubs.
// download() and the rest of uml.pdf still need to be added.
export class Game : public Subject {
  public:
    // Sets up the board and players from the command-line settings.
    explicit Game(const Options &options);
    ~Game() override;

    // From uml.pdf.
    bool move(char id, Direction dir);
    bool useAbility(int slot, const AbilityArgs &args);

    // Not in uml.pdf: needed by Controller, so add to uml-final.pdf.
    std::string abilityName(int slot) const;
    bool abilityUsed(int slot) const;
    void redraw();
    bool isOver() const;
    int winner() const;
};
