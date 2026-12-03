import <iostream>;
import <string>;
import <vector>;
import <stdexcept>;
import options;
import game;
import controller;

using namespace std;

int main(int argc, char *argv[]) {
    // Command-line arguments as C++ strings, without the program name.
    vector<string> args;
    for (int i = 1; i < argc; ++i) {
        args.push_back(argv[i]);
    }

    try {
        Options options = parseOptions(args);
        Game game{options};

        // PLACEHOLDER - expected to change. Owner: Karen (displays).
        // TODO: create TextDisplay (and GraphicsDisplay if options.graphics)
        // and attach them to game.

        Controller controller{game, cout, cout};
        controller.run(cin);
    } catch (invalid_argument &e) {
        // Bad command-line arguments or setup, e.g. -ability1 LLLFD.
        cerr << "Error: " << e.what() << endl;
        cerr << "Usage: ./raiinet [-ability1 <order>] [-ability2 <order>] "
             << "[-link1 <file>] [-link2 <file>] [-graphics]" << endl;
        return 1;
    }
}
