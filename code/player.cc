export module player;

import <memory>;
import <vector>;
import <string>;

import ability;
import types;
import link;


// Player: A player: owns links and ability cards, tracks downloads.
// Placeholder class; interface to be filled in from uml.pdf.
export class Player {
    int playerIndex; // 0 = P1, 1 = P2
    int downloadedData = 0;
    int downloadedVirus = 0;
    std::string abilityCodes;   // abilityCodes[slot] is that card's letter

    std::vector<std::unique_ptr<Link>> links;
    std::vector<std::unique_ptr<Ability>> abilities;   // nullptr once used

  public:
    Player(int playerIndex, std::vector<std::unique_ptr<Link>> links,
           std::vector<std::unique_ptr<Ability>> abilities);

    int getPlayerIndex() const;

    int getDownloadedData() const;
    int getDownloadedVirus() const;

    Link *findOwnedLink(char id);
    const Link *findOwnedLink(char id) const;

    char abilityCode(int slot) const;
    bool hasAbility(int slot) const;
    bool useAbility(int slot, GameContext &game, AbilityArgs &args);

    void recordDownload(const Link &link);
};
