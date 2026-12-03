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

using namespace std;

unique_ptr<Ability> AbilityFactory::create(char code) const {
    switch (code) {
        case 'L':
            return unique_ptr<Ability>{new LinkBoostAbility{}};
        case 'D':
            return unique_ptr<Ability>{new DownloadAbility{}};
        case 'S':
            return unique_ptr<Ability>{new ScanAbility{}};
        case 'P':
            return unique_ptr<Ability>{new PolarizeAbility{}};
        case 'H':
            return unique_ptr<Ability>{new HideAbility{}};
        case 'I':
            return unique_ptr<Ability>{new IceAbility{}};
        case 'T':
            return unique_ptr<Ability>{new TeleportAbility{}};
        case 'F':
            return unique_ptr<Ability>{new FirewallAbility{}};
        default:
            return nullptr;
    }
}

