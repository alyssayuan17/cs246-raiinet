module firewallability;

char FirewallAbility::code() const { return 'F'; }

// Needs a square (ability <N> <row> <col>) and no link, e.g. ability 2 1 3.
bool FirewallAbility::validate(GameContext &game, AbilityArgs &args) {
    if (!args.hasPos || args.hasLink) return false;
    return game.canPlaceFirewall(args.pos);
}

bool FirewallAbility::apply(GameContext &game, AbilityArgs &args) {
    game.placeFirewall(args.pos);
    return true;
}
