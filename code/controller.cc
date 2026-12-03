export module controller;

import <iostream>;
import <sstream>;
import <string>;
import <map>;
import <functional>;

import game;

// Controller: Reads commands from input or sequence files and dispatches to Game.
// It only reads input and calls Game; Game enforces the rules, and the
// displays draw the board.
export class Controller {
    Game &game;          // not owned; main owns the Game
    std::ostream &out;   // normal output, e.g. the abilities list
    std::ostream &err;   // error messages
    bool quit = false;
    bool announced = false;   // winner already printed
    int depth = 0;            // how many sequence files are running inside each other

    // Command name -> code that runs it. Each one reads its own arguments.
    // A new command needs one function and one entry in the constructor.
    std::map<std::string, std::function<void(std::istringstream &)>> commands;

    void runLine(const std::string &line);
    bool finished() const;

    void moveCommand(std::istringstream &args);
    void abilityCommand(std::istringstream &args);
    void abilitiesCommand(std::istringstream &args);
    void boardCommand(std::istringstream &args);
    void quitCommand(std::istringstream &args);
    void sequenceCommand(std::istringstream &args);

  public:
    Controller(Game &game, std::ostream &out, std::ostream &err);

    // Runs commands until quit, end of input, or the game is over.
    void run(std::istream &input);

    // Runs the commands in a file, then carries on from where it was called.
    // quit or game over inside the file also stops everything after it.
    void runSequence(const std::string &path);
};
