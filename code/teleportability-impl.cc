module teleportability;

char TeleportAbility::code() const { return 'T'; }

bool TeleportAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasLinkId && args.hasPos;
}

bool TeleportAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to teleport the chosen owned link.
    return false;
}
