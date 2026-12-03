export module link;

import <string>;
import <vector>;
import <memory>;
import <iostream>;

// The type and strength of one link, e.g. V3 is {'V', 3}.
export struct LinkSpec {
    char type;       // 'D' for data, 'V' for virus
    int strength;    // 1 to 4
};

// Link: A single data/virus piece; decides what it shows to each viewer.

// The owner is stored as a player index (0 = player 1, 1 = player 2) rather
// than a Player*, because Player owns its Links and modules cannot import
// each other in a cycle.
export class Link {
    char id;             // 'a'-'h' for player 1, 'A'-'H' for player 2
    int owner;           // index of the owning player
    char type;           // 'D' for data, 'V' for virus
    int strength;        // 1 (weakest) to 4 (strongest)
    bool revealed = false;
    bool boosted = false;
    int frozenTurns = 0;

  public:
    Link(char id, int owner, char type, int strength);

    char getId() const;
    int getOwner() const;
    char getType() const;
    int getStrength() const;
    bool isData() const;
    bool isVirus() const;
    bool isRevealed() const;
    bool isBoosted() const;
    bool isFrozen() const;

    // Number of squares this link moves per move (2 when boosted).
    int moveDistance() const;

    // Full label such as "V3" or "D1", regardless of who is looking.
    std::string label() const;

    // What the given player sees: the label if they own the link or it has
    // been revealed, otherwise "?".
    std::string displayFor(int viewer) const;

    void reveal();
    void hide();
    void polarize();          // data <-> virus, same strength
    void boost();
    void freeze(int turns);
    void tickTurn();          // call once per owner's turn to count down freeze
};

// Number of links each player starts with.
export inline constexpr int LinksPerPlayer = 8;

// The ID character for a player's index-th link: 'a'+index for player 0,
// 'A'+index for player 1.
export char linkIdFor(int owner, int index);

// Reads placement tokens such as "V1 D4 V3 V2 D3 V4 D2 D1" from in.
// Throws std::invalid_argument unless it holds exactly one of each of
// D1-D4 and V1-V4.
export std::vector<LinkSpec> readLinkSpecs(std::istream &in);

// Opens and reads a placement file (-link1 / -link2).
// Throws std::invalid_argument if the file can't be opened or is invalid.
export std::vector<LinkSpec> readLinkFile(const std::string &path);

// D1-D4 and V1-V4 in a random order (used when no placement file is given).
export std::vector<LinkSpec> randomLinkSpecs();

// Creates a player's links from specs; specs[i] becomes link linkIdFor(owner, i).
export std::vector<std::unique_ptr<Link>> createLinks(
    int owner, const std::vector<LinkSpec> &specs);
