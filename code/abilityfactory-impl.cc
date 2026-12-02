module abilityfactory;

import linkboostability;
import downloadability;
import scanability;
import polarizeability;
import hideability;
import iceability;
import teleportability;
import firewallability;

import <memory>;

AbilityFactory::AbilityFactory() {
    registry.emplace('L', [] { return std::make_unique<LinkBoostAbility>(); });
    registry.emplace('D', [] { return std::make_unique<DownloadAbility>(); });
    registry.emplace('S', [] { return std::make_unique<ScanAbility>(); });
    registry.emplace('P', [] { return std::make_unique<PolarizeAbility>(); });
    registry.emplace('H', [] { return std::make_unique<HideAbility>(); });
    registry.emplace('I', [] { return std::make_unique<IceAbility>(); });
    registry.emplace('T', [] { return std::make_unique<TeleportAbility>(); });
    registry.emplace('F', [] { return std::make_unique<FirewallAbility>(); });
}

std::unique_ptr<Ability> AbilityFactory::create(char code) const {
    auto it = registry.find(code);
    if (it == registry.end()) return nullptr;
    return (it->second)();
}
