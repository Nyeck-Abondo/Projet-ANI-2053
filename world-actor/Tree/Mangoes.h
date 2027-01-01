#pragma once
#ifndef __NKENTSEU_MANGOES_H__
#define __NKENTSEU_MANGOES_H__

#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "NKCanvas/Renderer/Core/NkVertexArray.h"
#include "NKPhysics/NKPhysics.h"
#include "NKLogger/NkLog.h"
#include "../global.h"

namespace nkentseu {
    namespace game {

        class Mangoes {
            public:
                Mangoes(math::NkVec2f pos);
                ~Mangoes();
                
                static bool LoadAssets(renderer::NkRenderTarget& tg, Mangoes& m);
                void Draw(renderer::NkRenderTarget& tg, const renderer::NkTransform& monde);
                void IniPhysicCoponent();
                
                //Getters
                renderer::NkTexture& GetTexture() { return mTex; }
                physics::NkBodyDef& GetBodyDef() { return mDef; }
                void SetPosition(math::NkVec2f p) {
                    if (!attached) return;
                    physics::NkRigidBody& r = *PhyWorld.GetBody(mBodyId);
                    mDef.position = {p.x, p.y, 0.f};
                    r.position = mDef.position;
                }
                math::NkVec2u& GetAnchorId() { return mAnchorId; }
                uint32 GetBodyId() { return mBodyId; }
                
                //setters
                void Detach() { attached = false; }
                void SetAnchorId(math::NkVec2u id) { mAnchorId = id; }

            private:
                static renderer::NkTexture mTex;
                renderer::NkSprite mSprite;
                collision::NkShape mCollShape;
                uint32 mBodyId;
                math::NkVec2u mAnchorId;
                physics::NkBodyDef mDef;
                bool attached = true;
        };

    }
}

#endif // __NKENTSEU_MANGOES_H__
