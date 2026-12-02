import <iostream>;
import <string>;

import ability;

int main() {
    std::string command;

    while (std::getline(std::cin, command)) {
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
        } else {
            std::cout << "Unknown command\n";
        }
    }
}
