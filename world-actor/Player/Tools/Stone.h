#pragma once
#ifndef __NKENTSEU_STONE_H__
#define __NKENTSEU_STONE_H__

#define VANISH_TIME 5.f

#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "NKCanvas/Renderer/Core/NkVertexArray.h"
#include "NKPhysics/NKPhysics.h"
#include "NKLogger/NkLog.h"
#include "../../global.h"

namespace nkentseu {
    namespace game {

        class Stone {
            public:
                Stone(math::NkVec2f pos);
                ~Stone();
                
                bool LoadAssets(renderer::NkRenderTarget& tg);
                void Draw(renderer::NkRenderTarget& tg);
                void IniPhysicCoponent();
                void ComputeImpulse(math::NkVec2f dir, float32 intensity);
                bool Vanished(float32 dt, uint32 ground);
    
                //Getters
                renderer::NkTexture& GetTexture() { return mTex; }
                physics::NkBodyDef& GetBodyDef() { return mDef; }
    
                //setters
                void Detach() { attached = false; }
                void SetPosition(math::NkVec2f pos) {
                    physics::NkRigidBody& r = *PhyWorld.GetBody(mBodyId);
                    r.position = {pos.x, pos.y, 0.f};
                }

            private:
                renderer::NkTexture mTex;
                renderer::NkSprite mSprite;
                collision::NkShape mCollShape;
                uint32 mBodyId;
                physics::NkBodyDef mDef;
                bool attached = true;
                bool mTouchGround = false;
        };

    }
}

#endif // __NKENTSEU_STONE_H__
