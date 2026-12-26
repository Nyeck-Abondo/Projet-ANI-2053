#pragma once
#ifndef __NKENTSEU_LAUNCHER_H__
#define __NKENTSEU_LAUNCHER_H__

#include "Player.h"

namespace nkentseu {
    namespace game {

        class Launcher : public Player {
            public:
            ~Launcher() {}

            void JumpToLeft (renderer::NkRenderTarget& tg, float32& dt) override;
            void JumpToRight (renderer::NkRenderTarget& tg, float32 dt) override;
            void WalkToLeft (renderer::NkRenderTarget& tg, float32 dt) override;
            void WalkToRight (renderer::NkRenderTarget& tg, float32 dt) override;
            void RunToRight (renderer::NkRenderTarget& tg, float32 dt) override;
            void RunToLeft (renderer::NkRenderTarget& tg, float32 dt) override;
            void StandBye (renderer::NkRenderTarget& tg, float32 dt) override;

            //actions de jeu
            void HideToLeft (renderer::NkRenderTarget& tg, float32 dt) override;
            void HideToRight (renderer::NkRenderTarget& tg, float32 dt) override;
            void WakeUp (renderer::NkRenderTarget& tg, float32 dt) override;
            void ThrowStoneToLeft(renderer::NkRenderTarget& tg, float32 dt);
            void ThrowStoneToRight(renderer::NkRenderTarget& tg, float32 dt);

            bool LoadPlayerAssets(renderer::NkRenderTarget& tg) override;
            private:
        };

    }
}

#endif // __NKENTSEU_LAUNCHER_H__
