export module activeplayerview;

import viewpoint;
import game;

// ActivePlayerView: Viewpoint that always shows the current player's view (default).
export class ActivePlayerView : public Viewpoint {
  public:
    ~ActivePlayerView() override;
    int viewer(const Game &game) const override;
};

ActivePlayerView::~ActivePlayerView() {}
