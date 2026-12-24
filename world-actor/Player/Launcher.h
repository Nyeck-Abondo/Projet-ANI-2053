#pragma once
#ifndef __NKENTSEU_LAUNCHER_H__
#define __NKENTSEU_LAUNCHER_H__

#include "Player.h"

namespace nkentseu {
    namespace game {

        class Launcher : public Player {
            public:
                ~Launcher() {}
                
                bool LoadPlayerAssets(renderer::NkRenderTarget& tg) override;
            private:
        };

    }
}

#endif // __NKENTSEU_LAUNCHER_H__
