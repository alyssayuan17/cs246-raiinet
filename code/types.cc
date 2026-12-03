export module types;

export enum class PlayerId { P1, P2 };

export enum class LinkType { Data, Virus };

// Small shared types named in uml.pdf (Direction, Position, AbilityArgs).

export enum class Direction { Up, Down, Left, Right };

// A square on the board. The top left corner is row 0, col 0.
export struct Position {
    int row;
    int col;
};

// The target typed after "ability <N>". Each Ability checks that it got
// the kind of target it needs.
export struct AbilityArgs {
    bool hasLink = false;
    char link = '\0';
    bool hasPos = false;
    Position pos{0, 0};

    bool hasDir = false;
    Direction dir = Direction::Up;

    bool hasPos2 = false;
    Position pos2{0, 0};
};
