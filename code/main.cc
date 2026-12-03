import <memory>;
import <iostream>;
import <stdexcept>;

import textdisplay;
import activeplayerview;
import viewpoint;
import options;
import game;
import controller;

using namespace std;

int main(int argc, char *argv[]) {
    try {
        Options options = parseOptions(argc, argv);
        Game game{options};

        // Attaches itself to game. Created after game, so it is destroyed first.
        TextDisplay text{game, unique_ptr<Viewpoint>{new ActivePlayerView{}}, cout};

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
