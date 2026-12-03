export module player;

import <vector>;
import <memory>;
import link;

// Player: A player: owns links and ability cards, tracks downloads.
//
// STAND-IN - replace with Alyssa's version (origin/alyssa) when merging.
// It has only the part of her interface that movement needs, with the same
// names: findOwnedLink, recordDownload, getDownloadedData/Virus. Her
// constructor also takes the ability cards; Game::Game will need to pass them.
export class Player {
    int playerIndex;   // 0 = player 1, 1 = player 2
    int downloadedData = 0;
    int downloadedVirus = 0;
    std::vector<std::unique_ptr<Link>> links;

  public:
    Player(int playerIndex, std::vector<std::unique_ptr<Link>> links);

    int getPlayerIndex() const;
    int getDownloadedData() const;
    int getDownloadedVirus() const;

    // The player's link with this ID, or nullptr if they have none.
    Link *findOwnedLink(char id);
    const Link *findOwnedLink(char id) const;

    // Adds link to this player's download counts.
    void recordDownload(const Link &link);
};
