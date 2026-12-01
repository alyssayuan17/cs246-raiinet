export module fixedplayerview;

import viewpoint;

// FixedPlayerView: Viewpoint locked to one player (supports the two-display design, Q1).
// Placeholder class; interface to be filled in from uml.pdf.
export class FixedPlayerView : public Viewpoint {
  public:
    FixedPlayerView();
    ~FixedPlayerView() override;
};
