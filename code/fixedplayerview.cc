export module fixedplayerview;

import viewpoint;
import game;

// FixedPlayerView: Viewpoint locked to one player (supports the two-display design, Q1).
// not used in main
export class FixedPlayerView : public Viewpoint {
    int player; // 0 or 1

  public:
    ~FixedPlayerView() override;
    explicit FixedPlayerView(int player);
    int viewer(const Game &game) const override;
};

FixedPlayerView::~FixedPlayerView() {}
