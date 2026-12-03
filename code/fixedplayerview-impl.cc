module fixedplayerview;

import game;

FixedPlayerView::FixedPlayerView(int player) : player{player} {}

int FixedPlayerView::viewer(const Game &) const {
    return player;
}
