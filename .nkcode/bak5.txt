#pragma once
#ifndef __NKENTSEU_PLAYER_H__
#define __NKENTSEU_PLAYER_H__

#include "NKPhysics/NKPhysics.h"
#include "NKImage/NKImage.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKLogger/NkLog.h"

namespace nkentseu {

    namespace game {

        class Player {
            public:
                ~Player() = default;
    
                //Deplacement des joueurs
                virtual void JumpToLeft (renderer::NkRenderTarget& tg, float32& dt) = 0;
                virtual void JumpToRight (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void WalkToLeft (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void WalkToRight (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void RunToRight (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void RunToLeft (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void StandBye (renderer::NkRenderTarget& tg, float32 dt) = 0;
                
                //actions de jeu
                virtual void HideToLeft (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void HideToRight (renderer::NkRenderTarget& tg, float32 dt) = 0;
                virtual void WakeUp (renderer::NkRenderTarget& tg, float32 dt) = 0;
    
                virtual bool LoadPlayerAssets(renderer::NkRenderTarget& tg) = 0;
    
                // Setter communs aux joueurs
                virtual void SetDetectionScore(uint32 v) {
                    mDetectScore = v;
                }

            protected:
                math::NkVec2f mPos;
                math::NkVec2f mVelocity;
                
                //gestion de la sprite d'images
                math::NkRect2f size;
                float32 mPeriod = 0.083f;
                float32 mWalkPeriod = 0.14f;
                NkImage mPlayerImg;
                NkImage mActionImg;
                renderer::NkSprite mSprite, mSpriteAction;
                renderer::NkSprite mActSprite;
                renderer::NkTexture mtex, mtexAction;
                float32 elapsed = 0.f;
                
    
                //stats de jeu
                uint32 mDetectScore;
                uint32 mPoints;
        };

    }
}

#endif // __NKENTSEU_PLAYER_H__
