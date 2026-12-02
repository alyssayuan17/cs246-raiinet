import <iostream>;
import <sstream>;
import <string>;

import ability;
import abilityfactory;

int main() {
    AbilityFactory abilityFactory;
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
            char code = '\0';
            iss >> code;

            if (code == '\0') {
                std::cout << "Usage: ability <code>\n";
                continue;
            }

            auto ability = abilityFactory.create(code);
            if (!ability) {
                std::cout << "Invalid ability code\n";
                continue;
            }

            std::cout << "Created ability " << ability->code() << "\n";
        } else {
            std::cout << "Unknown command\n";
        }
    }
}
