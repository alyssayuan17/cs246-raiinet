import <iostream>;
import <string>;
import <vector>;
import <stdexcept>;
import <memory>;
import textdisplay;
import activeplayerview;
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

        // Attaches itself to game. Created after game, so it is destroyed first.
        TextDisplay text{game, make_unique<ActivePlayerView>(), cout};

        // PLACEHOLDER - expected to change. Owner: Karen (GraphicsDisplay).
        // TODO: if options.graphics, create a GraphicsDisplay the same way.
        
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
