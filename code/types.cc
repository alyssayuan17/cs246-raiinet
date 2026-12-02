export module types;

// Small shared types named in uml.pdf (Direction, Position, AbilityArgs).

export enum class Direction { Up, Down, Left, Right };

// A square on the board. The top left corner is row 0, col 0.
export struct Position {
    int row;
    int col;
};

// The target typed after "ability <N>". Each Ability checks that it got
// the kind of target it needs.
// PLACEHOLDER - expected to change. Owner: Alyssa (abilities).
// TODO: add fields if a new ability needs a different kind of target.
// Controller relies on: these four fields.
export struct AbilityArgs {
    bool hasLink = false;
    char link = ' ';
    bool hasPos = false;
    Position pos{0, 0};
};
