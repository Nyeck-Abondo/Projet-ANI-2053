#include "global.h"

namespace {
    nkentseu::physics::NkPhysicsConfig MakePhyConfig() {
        nkentseu::physics::NkPhysicsConfig cfg;
        cfg.enable2D = true;
        cfg.gravity = {0, 9.81f, 0.f};
        cfg.velocityIters = 15;
        return cfg;
    }
}

nkentseu::physics::NkPhysicsWorld PhyWorld{ MakePhyConfig() };