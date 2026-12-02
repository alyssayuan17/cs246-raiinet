module linkboostability;

char LinkBoostAbility::code() const { return 'L'; }

bool LinkBoostAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId;
}

bool LinkBoostAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to boost the owned link.
    return false;
}
