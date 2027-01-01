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
                physics::NkCorpsP2D& r = allParts2D.corps[mRightSideId];
                physics::NkCorpsP2D& l = allParts2D.corps[mLeftSideId];

                math::NkVec2f hLp = {mLeftHandle.x, mLeftHandle.y - 50.f};
                math::NkVec2f hRp = {mRightHandle.x, mRightHandle.y - 50.f};

                rd.DrawFilledCircle(mLeftHandle, 7.f, math::NkColor::Cyan);
                rd.DrawFilledCircle(mRightHandle, 7.f, math::NkColor::Cyan);
                rd.DrawFilledCircle(hLp, 7.f, math::NkColor::Cyan);
                rd.DrawFilledCircle(hRp, 7.f, math::NkColor::Cyan);
                auto DrawChain = [&] (physics::NkCorpsP2D& a) {
                    for (uint32 i = a.debut; i < a.debut + a.nombre; i++) {
                        physics::NkParticule2D& p = allParts2D.particules[i];
                        math::NkVec2f center = {p.pos.x, p.pos.y};
                        center = VersEcran(center);
                        rd.DrawFilledCircle(center, 5.f);
                        logger.Warn("[PANIER] DESSIN DE LA PARTICULE {0}, POSITION {1}", i, p.pos);
                    }
                };
                DrawChain(c);
                DrawChain(r);
                DrawChain(l);
            }

            NKENTSEU_INLINE void InitPhysicComponent() {
                //placement du fond du PANIER
                math::NkVec2f lp = VersPhysique(mLeftHandle);
                math::NkVec2f rp = VersPhysique(mRightHandle);
                //bord gauche du PANIER
                math::NkVec2f hLp = VersPhysique({mLeftHandle.x, mLeftHandle.y - 50.f});
                math::NkVec2f hRp = VersPhysique({mRightHandle.x, mRightHandle.y - 50.f});
                mBodyId = (uint32)physics::NkCreerPontP2D(allParts2D, lp, rp);
                mLeftSideId = (uint32)physics::NkCreerPontP2D(allParts2D, hLp, lp);
                mRightSideId = (uint32)physics::NkCreerPontP2D(allParts2D, hRp, rp);
                logger.Warn("[PANIER] CREATION DU PANIER PHYSIQUE");
            }

            //setters
            NKENTSEU_INLINE void Move(math::NkVec2f m) {
                allParts2D.Translater(mBodyId, m);
                allParts2D.Translater(mLeftSideId, m);
                allParts2D.Translater(mRightSideId, m);
            }
            //getters
            NKENTSEU_INLINE math::NkVec2f& GetLefHandle() { return mLeftHandle; }
            NKENTSEU_INLINE math::NkVec2f& GetRightHandle() { return mRightHandle; }
            NKENTSEU_INLINE float32& GetMass() { return mMass; }

            private:
            static math::NkVec2f VersPhysique(math::NkVec2f px) { return {(px.x - 960.f) / 100.f, (1040.f - px.y) / 100.f}; }
            static math::NkVec2f VersEcran(math::NkVec2f m)     { return {960.f + m.x * 100.f, 1040.f - m.y * 100.f}; }

            math::NkVec2f mLeftHandle;
            math::NkVec2f mRightHandle;
            float32 mMass;
            uint32 mBodyId, mLeftSideId, mRightSideId;
        };

    }
}

#endif // __NKENTSEU_BASKET_H__
