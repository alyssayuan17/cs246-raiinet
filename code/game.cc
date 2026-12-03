export module game;

import <string>;
import <array>;
import ability;
import player;
import link;
import subject;
import types;
import options;

// Game owns the players and provides the context for their abilities.
export class Game : public Subject, private GameContext {
    std::array<Player, 2> players;
    int current = 0;
    bool abilityUsedThisTurn = false;

    int currentPlayerIndex() const override;
    Link *findLinkById(char id) override;

  public:
    // Sets up the board and players from the command-line settings.
    explicit Game(const Options &options);
    ~Game() override;

    // From uml.pdf.
    bool move(char id, Direction dir);
    bool useAbility(int slot, const AbilityArgs &args);

    std::string abilityName(int slot) const;
    bool abilityUsed(int slot) const;
    void redraw();
    bool isOver() const;
    int winner() const;
};
