module controller;

import <iostream>;
import <sstream>;
import <fstream>;
import <string>;
import <vector>;
import <stdexcept>;
import <cctype>;

import game;
import types;
import options;

using namespace std;

// Stops a sequence file that runs itself (directly or through other files)
// from running forever.
const int MaxSequenceDepth = 16;

// Helpers used only in this file.

// Throws if anything is left on the line after a command's arguments.
void checkNoExtra(istringstream &args, const string &usage) {
    string extra;
    if (args >> extra) throw invalid_argument{"too many words. Usage: " + usage};
}

// True if word is a whole number. "3" works; "3abc" and "abc" do not.
bool readInt(const string &word, int &n) {
    istringstream iss{word};
    char extra;
    return (iss >> n) && !(iss >> extra);
}

// True if word is a single letter, such as a link ID.
bool isLetter(const string &word) {
    return word.size() == 1 && isalpha(static_cast<unsigned char>(word[0]));
}

Direction readDirection(const string &word) {
    if (word == "up") return Direction::Up;
    if (word == "down") return Direction::Down;
    if (word == "left") return Direction::Left;
    if (word == "right") return Direction::Right;
    throw invalid_argument{"direction must be up, down, left, or right"};
}

Controller::Controller(Game &game, ostream &out, ostream &err)
    : game{game}, out{out}, err{err} {
    commands["move"] = [this](istringstream &args) { moveCommand(args); };
    commands["ability"] = [this](istringstream &args) { abilityCommand(args); };
    commands["abilities"] = [this](istringstream &args) { abilitiesCommand(args); };
    commands["board"] = [this](istringstream &args) { boardCommand(args); };
    commands["quit"] = [this](istringstream &args) { quitCommand(args); };
    commands["sequence"] = [this](istringstream &args) { sequenceCommand(args); };
}

void Controller::run(istream &input) {
    string line;
    while (!finished() && getline(input, line)) {
        runLine(line);
    }

    if (game.isOver() && !announced) {
        out << "Player " << game.winner() + 1 << " wins!" << endl;
        announced = true;
    }
}

bool Controller::finished() const {
    return quit || game.isOver();
}

// Runs one line. A bad line prints an error and changes nothing, so the
// next line still works.
void Controller::runLine(const string &line) {
    istringstream args{line};
    string name;
    if (!(args >> name)) return;   // blank line

    auto found = commands.find(name);
    if (found == commands.end()) {
        err << "Unknown command: " << name << endl;
        return;
    }

    try {
        found->second(args);
    } catch (invalid_argument &e) {
        err << "Invalid " << name << ": " << e.what() << endl;
    }
}

// move <link> <direction>, e.g. move a up
void Controller::moveCommand(istringstream &args) {
    const string usage = "move <link> <up|down|left|right>";
    string id, dir;
    if (!(args >> id >> dir)) throw invalid_argument{"usage: " + usage};
    checkNoExtra(args, usage);
    if (!isLetter(id)) throw invalid_argument{"link must be one letter, such as a or A"};

    // Game checks the rest: whether the link is yours and the move is legal.
    if (!game.move(id[0], readDirection(dir))) {
        err << "Illegal move. It is still your turn." << endl;
    }
}

// ability <N> [link] [row col]
// e.g. ability 1 b (Link Boost), ability 2 1 3 (Firewall), ability 3 b 1 3 (Teleport)
void Controller::abilityCommand(istringstream &args) {
    const string usage = "ability <1-5> [link] [row col]";
    string slotWord;
    if (!(args >> slotWord)) throw invalid_argument{"usage: " + usage};

    int slot;
    if (!readInt(slotWord, slot) || slot < 1 || slot > AbilitiesPerPlayer) {
        throw invalid_argument{"ability ID must be 1 to 5"};
    }

    vector<string> words;
    string word;
    while (args >> word) words.push_back(word);

    // Each ability checks that it got the kind of target it needs.
    AbilityArgs target;
    int n = words.size();
    int next = 0;
    if (n == 1 || n == 3) {
        if (!isLetter(words[0])) throw invalid_argument{"usage: " + usage};
        target.hasLink = true;
        target.link = words[0][0];
        next = 1;
    }
    if (n == 2 || n == 3) {
        if (!readInt(words[next], target.pos.row) || !readInt(words[next + 1], target.pos.col)) {
            throw invalid_argument{"row and column must be numbers"};
        }
        target.hasPos = true;
    }
    if (n > 3) throw invalid_argument{"too many words. Usage: " + usage};

    if (!game.useAbility(slot, target)) {
        err << "That ability can't be used now." << endl;
    }
}

// abilities: lists the current player's cards and which are used.
void Controller::abilitiesCommand(istringstream &args) {
    checkNoExtra(args, "abilities");
    for (int slot = 1; slot <= AbilitiesPerPlayer; ++slot) {
        out << slot << ": " << game.abilityName(slot);
        if (game.abilityUsed(slot)) out << " (used)";
        out << endl;
    }
}

void Controller::boardCommand(istringstream &args) {
    checkNoExtra(args, "board");
    game.redraw();
}

void Controller::quitCommand(istringstream &args) {
    checkNoExtra(args, "quit");
    quit = true;
}

// sequence <file>
void Controller::sequenceCommand(istringstream &args) {
    const string usage = "sequence <file>";
    string path;
    if (!(args >> path)) throw invalid_argument{"usage: " + usage};
    checkNoExtra(args, usage);
    runSequence(path);
}

void Controller::runSequence(const string &path) {
    if (depth >= MaxSequenceDepth) {
        err << "Sequence files nested more than " << MaxSequenceDepth
            << " deep. Does " << path << " run itself?" << endl;
        return;
    }

    ifstream file{path};
    if (!file) {
        err << "Can't open sequence file: " << path << endl;
        return;
    }

    ++depth;
    run(file);   // same loop as typed commands, reading from the file
    --depth;
}
