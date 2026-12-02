module ability;

bool Ability::use(Game &game, AbilityArgs &args) {
    if (!validate(game, args)) return false;
    return apply(game, args);
}