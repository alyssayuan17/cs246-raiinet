module scanability;

char ScanAbility::code() const { return 'S'; }

bool ScanAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId;
}

bool ScanAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to reveal the targeted opponent link.
    return false;
}
