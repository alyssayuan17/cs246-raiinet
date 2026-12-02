export module schedule;
import <iostream>;

export class Schedule {
    virtual void today() const = 0;
    void wakeUp() const;
    virtual void lectures() const = 0;
    virtual void tutorials() const;
    virtual void clubs() const;

  protected:
    std::ostream& out = std::cout;

  public:
    void routine() const;
};
