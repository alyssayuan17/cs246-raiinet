module firewallability;

char FirewallAbility::code() const { return 'F'; }

bool FirewallAbility::validate(GameContext &, AbilityArgs &args) {
    return args.hasPos;
}

bool FirewallAbility::apply(GameContext &, AbilityArgs &) {
    // TODO: call into Game to place a firewall on the chosen square.
    return false;
}
