module polarizeability;

import link;

char PolarizeAbility::code() const { return 'P'; }

bool PolarizeAbility::validate(GameContext &game, AbilityArgs &args) {
    return args.hasLink && !args.hasPos && game.findLinkById(args.link);
}

bool PolarizeAbility::apply(GameContext &game, AbilityArgs &args) {
    Link *link = game.findLinkById(args.link);
    if (!link) return false;
    link->polarize();
    return true;
}
