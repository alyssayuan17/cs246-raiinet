module schedule;
import <iostream>;

void Schedule::wakeUp() const {
    out << "07:30: get up" << std::endl;
}

void Schedule::tutorials() const {}

void Schedule::clubs() const {}

void Schedule::routine() const {
    today();
    wakeUp();
    lectures();
    tutorials();
    clubs();
}
