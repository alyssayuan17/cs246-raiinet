export module activeplayerview;

import viewpoint;

// ActivePlayerView: Viewpoint that always shows the current player's view (default).
// Placeholder class; interface to be filled in from uml.pdf.
export class ActivePlayerView : public Viewpoint {
  public:
    ActivePlayerView();
    ~ActivePlayerView() override;
};
