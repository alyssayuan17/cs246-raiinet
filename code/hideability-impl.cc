module hideability;

import link;

char HideAbility::code() const { return 'H'; }

bool HideAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasLink || args.hasPos) return false;

    Link *link = game.findLinkById(args.link);
    return link && link->getOwner() == game.currentPlayerIndex()
                && link->isRevealed();
}

bool HideAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;

    link->hide();
    return true;
}
