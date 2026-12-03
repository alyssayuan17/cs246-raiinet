export module observer;

// Observer redraws displays when the Game changes
// changed from uml update(&Game) --> update()
export class Observer {
  public:
    virtual void update() = 0;
    virtual ~Observer();
};

Observer::~Observer() {}
