import schedule;
import monday;
import tuesday;
import wednesday;
import thursday;
import friday;
import <vector>;
import <memory>;

int main() {
    std::vector<std::unique_ptr<Schedule>> week;
    week.emplace_back(std::make_unique<Monday>());
    week.emplace_back(std::make_unique<Tuesday>());
    week.emplace_back(std::make_unique<Wednesday>());
    week.emplace_back(std::make_unique<Thursday>());
    week.emplace_back(std::make_unique<Friday>());

    for (auto& day: week) {
        day->routine();
    }
}
