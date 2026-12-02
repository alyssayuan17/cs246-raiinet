export module types;

export enum class PlayerId { P1, P2 };

export enum class LinkType { Data, Virus };

export enum class Direction { Up, Down, Left, Right };

export struct Position {
    int row;
    int col;
};