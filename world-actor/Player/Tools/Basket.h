#pragma once
#ifndef __NKENTSEU_BASKET_H__
#define __NKENTSEU_BASKET_H__

#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKPhysics/NKPhysics.h"
#include "NKLogger/NkLog.h"
#include "../../global.h"

namespace nkentseu {
    namespace game {

        class Basket {
            public:
            Basket(math::NkVec2f lpos, math::NkVec2f rpos) {
                mLeftHandle = lpos;
                mRightHandle = rpos;
            }

            ~Basket() {}

            NKENTSEU_INLINE void Draw(renderer::NkRenderTarget& tg) {
                renderer::NkRenderer2D rd = tg.GetRenderer2D();
                physics::NkCorpsP2D& c = allParts2D.corps[mBodyId];
                rd.DrawFilledCircle(mLeftHandle, 7.f, math::NkColor::Cyan);
                rd.DrawFilledCircle(mRightHandle, 7.f, math::NkColor::Cyan);
                for (uint32 i = c.debut; i < c.debut + c.nombre; i++) {
                    physics::NkParticule2D& p = allParts2D.particules[i];
                    math::NkVec2f center = {p.pos.x, p.pos.y};
                    center = VersEcran(center);
                    rd.DrawFilledCircle(center, 5.f);
                    logger.Warn("[PANIER] DESSIN DE LA PARTICULE {0}, POSITION {1}", i, p.pos);
                }
            }

            NKENTSEU_INLINE void InitPhysicComponent() {
                math::NkVec2f lp = VersPhysique(mLeftHandle);
                math::NkVec2f rp = VersPhysique(mRightHandle);
                mBodyId = (uint32)physics::NkCreerPontP2D(allParts2D, lp, rp);
                logger.Warn("[PANIER] CREATION DU PANIER PHYSIQUE");
            }

            //setters
            NKENTSEU_INLINE void MoveHandles(math::NkVec2f m) {
                mLeftHandle += m;
                mRightHandle += m;
            }
            //getters
            NKENTSEU_INLINE math::NkVec2f& GetLefHandle() { return mLeftHandle; }
            NKENTSEU_INLINE math::NkVec2f& GetRightHandle() { return mRightHandle; }
            NKENTSEU_INLINE float32& GetMass() { return mMass; }

            private:
            static math::NkVec2f VersPhysique(math::NkVec2f px) { return {px.x / 100.f, (1080.f - px.y) / 100.f}; }
            static math::NkVec2f VersEcran(math::NkVec2f m)     { return {m.x * 100.f, 1080.f - m.y * 100.f}; }
            
            math::NkVec2f mLeftHandle;
            math::NkVec2f mRightHandle;
            float32 mMass;
            uint32 mBodyId;
        };

    }
}

#endif // __NKENTSEU_BASKET_H__
