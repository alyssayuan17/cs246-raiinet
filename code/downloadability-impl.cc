module downloadability;

import link;

char DownloadAbility::code() const { return 'D'; }

bool DownloadAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasLink || args.hasPos) return false;
    Link *link = game.findLinkById(args.link);
    return link && link->getOwner() != game.currentPlayerIndex();
}

bool DownloadAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;
    game.download(game.currentPlayerIndex(), *link);
    return true;
}
