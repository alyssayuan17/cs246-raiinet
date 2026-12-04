export module types;

// Small shared types named in uml.pdf (Direction, Position, AbilityArgs).

export struct Direction {
    inline static const int Up = 0;
    inline static const int Down = 1;
    inline static const int Left = 2;
    inline static const int Right = 3;
};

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
};
