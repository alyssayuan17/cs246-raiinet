module activeplayerview;

import game;

int ActivePlayerView::viewer(const Game &game) const {
    return game.currentPlayer();
}
