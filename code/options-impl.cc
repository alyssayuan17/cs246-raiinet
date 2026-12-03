module options;

import <string>;
import <vector>;
import <stdexcept>;

using namespace std;

void checkAbilityOrder(const string &order, const string &known) {
    if (static_cast<int>(order.size()) != AbilitiesPerPlayer) {
        throw invalid_argument{"ability order must be exactly 5 letters: " + order};
    }
    for (char letter : order) {
        if (known.find(letter) == string::npos) {
            throw invalid_argument{"unknown ability letter " + string(1, letter) + " in " + order};
        }
        int copies = 0;
        for (char other : order) {
            if (other == letter) ++copies;
        }
        if (copies > MaxCopies) {
            throw invalid_argument{"at most 2 copies of each ability: " + order};
        }
    }
}

Options parseOptions(const vector<string> &args, const string &known) {
    Options options;
    int count = args.size();

    for (int i = 0; i < count; ++i) {
        const string &flag = args[i];

        if (flag == "-graphics") {
            options.graphics = true;
        } else if (flag == "-ability1" || flag == "-ability2" ||
                   flag == "-link1" || flag == "-link2") {
            // These flags need a value after them, e.g. -ability1 LFDSP.
            if (i + 1 >= count || args[i + 1].empty() || args[i + 1][0] == '-') {
                throw invalid_argument{flag + " needs a value after it"};
            }
            const string &value = args[i + 1];
            ++i;  // skip the value; it has been used

            int player = flag.back() - '1';  // last character: '1' -> 0, '2' -> 1
            if (flag.starts_with("-ability")) {
                checkAbilityOrder(value, known);
                options.abilities[player] = value;
            } else {
                options.linkFiles[player] = value;
            }
        } else {
            throw invalid_argument{"unknown option: " + flag};
        }
    }
    return options;
}

Options parseOptions(int argc, char *argv[]) {
    vector<string> args;
    for (int i = 1; i < argc; ++i) {
        args.push_back(argv[i]);
    }
    return parseOptions(args);
}
