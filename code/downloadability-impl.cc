module downloadability;

char DownloadAbility::code() const { return 'D'; }

bool DownloadAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId;
}

bool DownloadAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to download the targeted opponent link.
    return false;
}
