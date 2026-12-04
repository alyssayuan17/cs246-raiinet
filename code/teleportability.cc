export module teleportability;

import ability;
import types;

// TeleportAbility: T - Teleport: moves an owned link to an empty non-port square.
export class TeleportAbility : public Ability {
  public:
    TeleportAbility() = default;
    ~TeleportAbility() override;

    char code() const override;

  protected:
    bool validate(GameContext &game, AbilityArgs &args) override;
    bool apply(GameContext &game, AbilityArgs &args) override;
};

TeleportAbility::~TeleportAbility() {}
