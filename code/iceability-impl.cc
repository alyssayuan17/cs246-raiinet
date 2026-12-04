module iceability;

import link;

char IceAbility::code() const { return 'I'; }

bool IceAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasLink || args.hasPos) return false;

    Link *link = game.findLinkById(args.link);
    if (!link || link->getOwner() == game.currentPlayerIndex()) return false;
    if (link->isFrozen()) return false;

    return game.hasMoveWithout(*link);
}

bool IceAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;

    link->freeze(2);
    return true;
}
