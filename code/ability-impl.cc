module ability;

bool Ability::use(GameContext &game, AbilityArgs &args) {
    if (!validate(game, args)) return false;
    return apply(game, args);
}
