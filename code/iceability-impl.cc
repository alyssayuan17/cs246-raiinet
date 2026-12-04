module iceability;

import link;

char IceAbility::code() const { return 'I'; }

bool IceAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasLink || args.hasPos) return false;

    Link *link = game.findLinkById(args.link);
    return link && link->getOwner() != game.currentPlayerIndex()
                && !link->isFrozen();
}

bool IceAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;
    
    link->freeze(1);
    return true;
}
