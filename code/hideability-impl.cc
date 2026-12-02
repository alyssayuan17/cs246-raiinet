module hideability;

char HideAbility::code() const { return 'H'; }

bool HideAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId;
}

bool HideAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to hide the chosen owned link.
    return false;
}
