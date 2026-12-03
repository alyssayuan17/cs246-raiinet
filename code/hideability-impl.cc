module hideability;

char HideAbility::code() const { return 'H'; }

bool HideAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLink;
}

bool HideAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to hide the chosen owned link.
    return false;
}
