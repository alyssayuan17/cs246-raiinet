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
    if (code == 'L') return make_unique<LinkBoostAbility>();
    if (code == 'D') return make_unique<DownloadAbility>();
    if (code == 'S') return make_unique<ScanAbility>();
    if (code == 'P') return make_unique<PolarizeAbility>();
    if (code == 'H') return make_unique<HideAbility>();
    if (code == 'I') return make_unique<IceAbility>();
    if (code == 'T') return make_unique<TeleportAbility>();
    if (code == 'F') return make_unique<FirewallAbility>();
    return nullptr;
}

