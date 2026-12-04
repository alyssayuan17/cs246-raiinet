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
            return make_unique<LinkBoostAbility>();
        case 'D':
            return make_unique<DownloadAbility>();
        case 'S':
            return make_unique<ScanAbility>();
        case 'P':
            return make_unique<PolarizeAbility>();
        case 'H':
            return make_unique<HideAbility>();
        case 'I':
            return make_unique<IceAbility>();
        case 'T':
            return make_unique<TeleportAbility>();
        case 'F':
            return make_unique<FirewallAbility>();
        default:
            return nullptr;
    }
}

