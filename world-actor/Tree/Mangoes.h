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
                void Draw(renderer::NkRenderTarget& tg);
                void IniPhysicCoponent();
                
                //Getters
                renderer::NkTexture& GetTexture() { return mTex; }
                physics::NkBodyDef& GetBodyDef() { return mDef; }
                
                //setters
                void Detach() { attached = false; }

            private:
                static renderer::NkTexture mTex;
                renderer::NkSprite mSprite;
                collision::NkShape mCollShape;
                uint32 mBodyId;
                physics::NkBodyDef mDef;
                bool attached = true;
        };

    }
}

#endif // __NKENTSEU_MANGOES_H__
