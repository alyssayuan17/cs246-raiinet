module linkboostability;

import link;

char LinkBoostAbility::code() const { return 'L'; }

bool LinkBoostAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasLink || args.hasPos) return false;

    Link *link = game.findLinkById(args.link);
    if (!link) return false;

    return link->getOwner() == game.currentPlayerIndex();
}

bool LinkBoostAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;

    link->boost();
    return true;
}
