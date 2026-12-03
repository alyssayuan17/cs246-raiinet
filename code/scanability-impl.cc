module scanability;

import link;

char ScanAbility::code() const { return 'S'; }

bool ScanAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasLink || args.hasPos) return false;

    Link *link = game.findLinkById(args.link);
    if (!link) return false;

    // scan is meant to target an opponent link
    if (link->getOwner() == game.currentPlayerIndex()) return false;

    // if it's already revealed, scanning again does nothing -> reject
    if (link->isRevealed()) return false;

    return true;
}

bool ScanAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;

    link->reveal();
    return true;
}
