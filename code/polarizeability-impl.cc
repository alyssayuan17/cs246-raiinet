module polarizeability;

char PolarizeAbility::code() const { return 'P'; }

bool PolarizeAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId;
}

bool PolarizeAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to polarize the targeted link.
    return false;
}
