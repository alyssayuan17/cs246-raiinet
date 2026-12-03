export module subject;

import <vector>;
import observer;

// Subject: Holds attached observers and notifies them when state changes.
export class Subject {
    std::vector<Observer *> observers;

  public:
    virtual ~Subject();
    void attach(Observer *o);
    void detach(Observer *o);

  protected:
    void notify();
};

Subject::~Subject() {}
