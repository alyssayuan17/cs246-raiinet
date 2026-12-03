module player;

import <vector>;
import <memory>;
import <utility>;
import link;

using namespace std;

// STAND-IN - see player.cc.

Player::Player(int playerIndex, vector<unique_ptr<Link>> links)
    : playerIndex{playerIndex}, links{move(links)} {}

int Player::getPlayerIndex() const { return playerIndex; }

int Player::getDownloadedData() const { return downloadedData; }

int Player::getDownloadedVirus() const { return downloadedVirus; }

Link *Player::findOwnedLink(char id) {
    for (auto &link : links) {
        if (link->getId() == id) return link.get();
    }
    return nullptr;
}

const Link *Player::findOwnedLink(char id) const {
    for (auto &link : links) {
        if (link->getId() == id) return link.get();
    }
    return nullptr;
}

void Player::recordDownload(const Link &link) {
    if (link.isData()) ++downloadedData;
    else ++downloadedVirus;
}
