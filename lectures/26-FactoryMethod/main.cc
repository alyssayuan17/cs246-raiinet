#include "water.h"
#include "grass.h"
#include "fire.h"
#include "electric.h"
#include "species.h"
#include "flying.h"
#include "bug.h"
#include "rock.h"
#include "ground.h"
#include "steel.h"
#include "groundmove.h"

#include "route5.h"
#include "coldstorage.h"

int main() {
    Pokemon* exca = new Species{"Excadrill", {110, 135, 60, 50, 65, 88}};
    exca = new Ground{exca};
    exca = new Steel{exca};
    exca->learn(new GroundMove{"Earthquake", Category::Physical, 100, 15});
    /*

    Pokemon* ludicolo = new Species{"Ludicolo", 80, 70, 70, 90, 100, 70};
    ludicolo = new Grass{ludicolo};
    ludicolo = new Water{ludicolo};

    Pokemon* rotom_mow = new Species{"Rotom-Mow", 50, 65, 107, 105, 107, 86};
    rotom_mow = new Grass{rotom_mow};
    rotom_mow = new Electric{rotom_mow};

    Pokemon* aero = new Species{"Aerodactyl", 80, 105, 65, 60, 75, 130};
    aero = new Rock{aero};
    aero = new Flying{aero};

    // Use all attacks
    exca->attack(*ludicolo);
    exca->attack(*rotom_mow);
    exca->attack(*aero);

    delete exca;
    delete ludicolo;
    delete rotom_mow;
    delete aero;
    */
    Route5 r;
    ColdStorage cs;
    Pokemon* encounter = cs.spawn();

    exca->attack(*encounter);
    delete exca;
    delete encounter;
}
