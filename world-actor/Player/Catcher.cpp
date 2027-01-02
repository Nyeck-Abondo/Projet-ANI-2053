#include "Catcher.h"

namespace nkentseu {
    namespace game {

        bool Catcher::LoadPlayerAssets(renderer::NkRenderTarget& tg) {
            if (!mPlayerImg.Load("ressources/catch.png", 4)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CHARGEMENT DE LA SPRITE DE L'ATTRAPEUR");
                return false;
            }
            if (!mtex.LoadFromImage(*tg.GetRenderer(), mPlayerImg)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CREATION DE LA TEXTURE");
                return false;
            }
            mSprite.SetTexture(mtex);
            if (!mActionImg.Load("ressources/catch-actions.png")) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CHARGEMENT DE LA SPRITE D'ACTIONS DE L'ATTRAPEUR");
                return false;
            }
            if (!mtexAction.LoadFromImage(*tg.GetRenderer(), mActionImg)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CREATION DE LA TEXTURE");
                return false;
            }

            mSpriteAction.SetTexture(mtexAction);
            logger.Warn("[MISSIOM MANGUE] : creation de la sprite");
            return true;
        }

        void Catcher::RunToLeft (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mPeriod) {
                math::NkRect2i r = {197 + 216 * i, 262,  92, 116};
                mSprite.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Catcher::RunToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mPeriod) {
                math::NkRect2i r = {190 + 216 * i, 383,  92, 117};
                mSprite.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Catcher::JumpToRight(renderer::NkRenderTarget& tg, float32 dt) {

        }

        void Catcher::JumpToLeft (renderer::NkRenderTarget& tg, float32& dt) {

        }

        void Catcher::WalkToLeft(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {206 + 215 * i,  12,  71, 122};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            b->position.x -= 5.f;
            tg.Draw(mSprite);
        }

        void Catcher::WalkToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {208 + 214 * i, 136,  72, 123};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            b->position += 5.f;
            tg.Draw(mSprite);
        }

        void Catcher::StandBye (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.30f) {
                math::NkRect2i r = {260 + 195 * i, 504,  44, 116};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSpriteAction);
        }

        void Catcher::HideToLeft(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.08f) {
                math::NkRect2i r = {316 + 163 * i, 141,  59, 115};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                if (i == 4) {
                    i = 4;
                }
                elapsed = 0;
            }
            tg.Draw(mSpriteAction);
        }

        void Catcher::HideToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.08f) {
                math::NkRect2i r = {313 + 166 * i,  20,  60, 115};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSpriteAction);
        }

        void Catcher::WakeUp (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 5;
            elapsed += dt;
            if (elapsed >= 0.10f) {
                math::NkRect2i r = {316 + 163 * i, 141,  59, 115};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i--;
                elapsed = 0;
            }
            if (i == 0) {
                i = 4;
            }
            tg.Draw(mSpriteAction);
        }

        void Catcher::PullBagToLeft (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {291 + 165 * i, 265,  95, 112};
                mSprite.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSpriteAction);
        }

        void Catcher::PullBagToRight (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {303 + 165 * i, 386,  95, 112};
                mSprite.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSpriteAction);
        }
    }
}
