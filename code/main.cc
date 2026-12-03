import <iostream>;
import <sstream>;
import <string>;

import ability;
import abilityfactory;
import link;
import player;
import types;

import <array>;
import <memory>;
import <vector>;

namespace {

std::array<std::unique_ptr<Ability>, 5> makeAbilities(const std::string &codes,
                                                     const AbilityFactory &factory) {
    std::array<std::unique_ptr<Ability>, 5> out;
    for (int i = 0; i < 5; ++i) {
        out[i] = factory.create(codes.at(i));
    }
    return out;
}

class DummyGame : public GameContext {
    int current = 0;
    Player *p1 = nullptr;
    Player *p2 = nullptr;

    public:
        DummyGame(Player &p1, Player &p2) : p1{&p1}, p2{&p2} {}

        int currentPlayerIndex() const override { return current; }

        void setCurrentPlayerIndex(int idx) { current = idx; }

        Link *findLinkById(char id) override {
            if (auto *l = p1->findOwnedLink(id)) return l;
            return p2->findOwnedLink(id);
        }
};

} // namespace

int main() {
    AbilityFactory abilityFactory;

    Player p1{0, createLinks(0, randomLinkSpecs()), makeAbilities("LDSPI", abilityFactory)};
    Player p2{1, createLinks(1, randomLinkSpecs()), makeAbilities("LDSPI", abilityFactory)};
    DummyGame game{p1, p2};

    Player *current = &p1;

    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream iss{line};
        std::string command;
        iss >> command;

        if (command == "") continue;

        if (command == "quit") {
            break;
        }

        if (command == "board") {
            std::cout <<
                "Player 1:\n"
                "Downloaded: 0D, 0V\n"
                "Abilities: 5\n"
                "a: V1 b: D4 c: V3 d: V2\n"
                "e: D3 f: V4 g: D2 h: D1\n"
                "========\n"
                "abcSSfgh\n"
                "...de...\n"
                "........\n"
                "........\n"
                "........\n"
                "........\n"
                "...DE...\n"
                "ABCSSFGH\n"
                "========\n"
                "Player 2:\n"
                "Downloaded: 0D, 0V\n"
                "Abilities: 5\n"
                "A: ? B: ? C: ? D: ?\n"
                "E: ? F: ? G: ? H: ?\n";
        } else if (command == "ability") {
            int slot = 0;
            char linkId = '\0';
            iss >> slot >> linkId;

            if (slot < 1 || slot > 5 || linkId == '\0') {
                std::cout << "Usage: ability <1-5> <linkId>\n";
                continue;
            }

            AbilityArgs args;
            args.hasLinkId = true;
            args.linkId = linkId;

            bool ok = current->useAbility(slot - 1, game, args);
            if (ok) {
                std::cout << "Ability used\n";
            } else {
                std::cout << "Invalid ability use\n";
            }
        } else if (command == "turn") {
            if (current == &p1) {
                current = &p2;
                game.setCurrentPlayerIndex(1);
            } else {
                current = &p1;
                game.setCurrentPlayerIndex(0);
            }
            std::cout << "Turn switched\n";
        } else {
            std::cout << "Unknown command\n";
        }
    }
}
