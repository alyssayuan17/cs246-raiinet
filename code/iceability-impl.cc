module iceability;

char IceAbility::code() const { return 'I'; }

bool IceAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId;
}

bool IceAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to freeze the targeted opponent link.
    return false;
}
