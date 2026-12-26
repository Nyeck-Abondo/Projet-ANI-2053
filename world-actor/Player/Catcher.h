#pragma once

#include "Player.h"

namespace nkentseu {
    namespace game {

        class Catcher : public Player {
            public:
            ~Catcher() {}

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

            bool LoadPlayerAssets(renderer::NkRenderTarget& tg) override;
            void PullBagToLeft (renderer::NkRenderTarget& tg, float32 dt);
            void PullBagToRight (renderer::NkRenderTarget& tg, float32 dt);
            private:
        };

    }
}
