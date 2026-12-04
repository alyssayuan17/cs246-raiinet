export module game;

import <string>;
import <vector>;

import ability;
import subject;
import types;
import options;
import board;
import cell;
import player;
import link;

// Game: Model: owns board and players, enforces rules, notifies displays.
export class Game : public Subject, private GameContext {
    Board board;
    std::vector<Player> players;          // index 0 is player 1
    int current = 0;                      // index of the player whose turn it is
    int winnerIndex = -1;                 // -1 until someone wins

    bool abilityUsedThisTurn = false;

    int currentPlayerIndex() const override;
    Link *findLinkById(char id) override;
    bool canPlaceFirewall(Position pos) const override;
    void placeFirewall(Position pos) override;
    bool hasMoveWithout(const Link &excluded) const override;
    bool teleportLink(char id, Position destination) override;

    bool getLegalMove(const Link &link, Direction dir,
                      Position &from, Position &to) const;
    bool applyLandingEffects(Link &link, const Cell &destination);

    // Ends the current player's turn and passes it to the next player.
    void endTurn();

  public:
    // Sets up the board and players from the command-line settings.
    // Throws std::invalid_argument if a link file is missing or invalid.
    explicit Game(const Options &options);
    ~Game() override;

    // From uml.pdf.
    // Moves the current player's link id one step (two if boosted) in dir,
    // then handles exits, server ports, firewalls, and battles and ends the
    // turn. Returns false, changing nothing, if the move is illegal.
    bool move(char id, Direction dir);
    bool useAbility(int slot, const AbilityArgs &args);

    // From uml.pdf (players are indices, as in Link::getOwner()).
    // Player `by` downloads link: it leaves the board (if on it), is
    // revealed, and counts toward by's downloads. Also checks for a winner.
    // Abilities such as Download can call this too.
    void download(int by, Link &link) override;

    // Not in uml.pdf: needed by Controller, so add to uml-final.pdf.
    std::string abilityName(int slot) const;
    bool abilityUsed(int slot) const;
    void redraw();
    bool isOver() const;
    int winner() const;

    // Not in uml.pdf: what the displays read, so add to uml-final.pdf.
    int currentPlayer() const;
    int playerCount() const;
    const Board &getBoard() const;
    const Player &getPlayer(int index) const;
    int abilitiesLeft(int player) const;
};

int Game::currentPlayerIndex() const { return current; }
