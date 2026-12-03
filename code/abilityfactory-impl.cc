module abilityfactory;

import <memory>;

import linkboostability;
import downloadability;
import scanability;
import polarizeability;
import hideability;
import iceability;
import teleportability;
import firewallability;


std::unique_ptr<Ability> AbilityFactory::create(char code) const {
    switch (code) {
        case 'L':
            return std::unique_ptr<Ability>{new LinkBoostAbility{}};
        case 'D':
            return std::unique_ptr<Ability>{new DownloadAbility{}};
        case 'S':
            return std::unique_ptr<Ability>{new ScanAbility{}};
        case 'P':
            return std::unique_ptr<Ability>{new PolarizeAbility{}};
        case 'H':
            return std::unique_ptr<Ability>{new HideAbility{}};
        case 'I':
            return std::unique_ptr<Ability>{new IceAbility{}};
        case 'T':
            return std::unique_ptr<Ability>{new TeleportAbility{}};
        case 'F':
            return std::unique_ptr<Ability>{new FirewallAbility{}};
        default:
            return nullptr;
    }
}

