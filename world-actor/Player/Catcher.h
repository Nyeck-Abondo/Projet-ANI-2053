#pragma once

#include "Player.h"

namespace nkentseu {
    namespace game {

        class Catcher : public Player {
            public:
            Catcher(math::NkVec2f pos) : Player(pos) {
                // le lanceur a pour indice 1 et le receptionniste 2
                // ces indices leurs sont reserves les reste des corps commenceront
                // a l'indice 3 les joueurs sont les premiers crees
                mBodyId = PhyWorld.CreateBody(mPlayerDef, mCollShape);
            }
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

            //intitialisation de la physiques
            void InitPhysic(math::NkVec2f limits) override {
                mCollShape = collision::NkShape::Box2D({mPlayerDef.position.x, mPlayerDef.position.y}, {44.f, 50.f});
                mBodyId = PhyWorld.CreateBody(mPlayerDef, mCollShape);
                logger.Warn("Creation du  joueur 1");
                mLimits = limits;
            }
            private:
        };

    }
}
