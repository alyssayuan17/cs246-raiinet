module teleportability;

char TeleportAbility::code() const { return 'T'; }

bool TeleportAbility::validate(GameContext &game, AbilityArgs &args) {
    return args.hasLink && args.hasPos;
}

bool TeleportAbility::apply(GameContext &game, AbilityArgs &args) {
    return game.teleportLink(args.link, args.pos);
}
