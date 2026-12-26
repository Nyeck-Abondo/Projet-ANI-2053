#pragma once
#ifndef __NKENTSEU_LAUNCHER_H__
#define __NKENTSEU_LAUNCHER_H__

#include "Player.h"

namespace nkentseu {
    namespace game {

        class Launcher : public Player {
            public:
            Launcher(math::NkVec2f pos) : Player(pos) {
                // le lanceur a pour indice 1 et le receptionniste 2
                // ces indices leurs sont reserves les reste des corps commenceront
                // a l'indice 3 les joueurs sont les premiers crees
            }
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

            //intitialisation de la physiques
            void InitPhysic(math::NkVec2f limits) override {
                mCollShape = collision::NkShape::Box2D({mPlayerDef.position.x, mPlayerDef.position.y}, {50.f, 100.f});
                mBodyId = PhyWorld.CreateBody(mPlayerDef, mCollShape);
                logger.Warn("Creation du  joueur 1");
                mLimits = limits;
            }
        };

    }
}

#endif // __NKENTSEU_LAUNCHER_H__
