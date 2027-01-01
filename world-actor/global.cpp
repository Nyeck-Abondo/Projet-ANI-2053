#include "global.h"

namespace {
    nkentseu::physics::NkPhysicsConfig MakePhyConfig() {
        nkentseu::physics::NkPhysicsConfig cfg;
        cfg.enable2D = true;
        cfg.gravity = {0, -2.81f, 0.f};
        cfg.velocityIters = 8;
        return cfg;
    }
}

nkentseu::physics::NkPhysicsWorld PhyWorld{ MakePhyConfig() };
nkentseu::physics::NkParticules2D allParts2D, mParts2D;