#include "Launcher.h"

namespace nkentseu {
    namespace game {

        void Launcher::JumpToLeft (renderer::NkRenderTarget& tg, float32& dt) {

        }

        bool Launcher::LoadPlayerAssets(renderer::NkRenderTarget& tg) {
            if (!mPlayerImg.Load("ressources/g.png", 4)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CHARGEMENT DE LA SPRITE DU LANCEUR");
                return false;
            }
            if (!mtex.LoadFromImage(*tg.GetRenderer(), mPlayerImg)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CREATION DE LA TEXTURE");
                return false;
            }
            mSprite.SetTexture(mtex);

            if (!mActionImg.Load("ressources/Launcher-actions.png")) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CHARGEMENT DE LA SPRITE D'ACTIONS DU LANCEUR");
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

        void Launcher::RunToLeft (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mPeriod) {
                math::NkRect2i r = {189 + 216 * i, 268, 100, 110};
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

        void Launcher::RunToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
            if (elapsed >= mPeriod) {
                math::NkRect2i r = {190 + 216 * i, 388,  99, 112};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            b->position.x += 15.f;
            mHiding = false;
            mStanding = false;
            tg.Draw(mSprite);
        }

        void Launcher::JumpToRight(renderer::NkRenderTarget& tg, float32 dt) {

        }

        void Launcher::WalkToLeft(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {203 + 216 * i,  17,  75, 117};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            b->position.x -= 5.f;
            if (b->linearVelocity.x <= -20.0f) {
                b->linearVelocity.x = -20.0f;
            }
            mHiding = false;
            mStanding = false;
            tg.Draw(mSprite);
        }

        void Launcher::WalkToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {201 + 216 * i, 141,  76, 118};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            b->position.x += 5.f;
            mHiding = false;
            mStanding = false;
            tg.Draw(mSprite);
        }

        void Launcher::StandBye (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.30f) {
                math::NkRect2i r = {260 + 195 * i, 504,  44, 116};
                mSpriteAction.SetTextureRect(r);
                mSpriteAction.SetOrigin({r.width * 0.5f, r.height * 0.5f});
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            mHiding = false;
            mStanding = true;
            tg.Draw(mSpriteAction);
        }

        void Launcher::HideToLeft(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.08f) {
                math::NkRect2i r = {258 + 194 * i, 138,  54, 117};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                if (i == 4) {
                    i = 4;
                }
                elapsed = 0;
            }

            mHiding = true;
            mStanding = false;
            tg.Draw(mSpriteAction);
        }

        void Launcher::HideToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.08f) {
                math::NkRect2i r = {253 + 195 * i,  17,  55, 116};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }

            mHiding = true;
            mStanding = false;
            tg.Draw(mSpriteAction);
        }

        void Launcher::WakeUp (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 4;
            elapsed += dt;
            if (elapsed >= 0.10f) {
                math::NkRect2i r = {237 + 191 * i, 384, 105, 114};
                mSpriteAction.SetTextureRect(r);
                mSpriteAction.SetPosition({1800, 600});
                i--;
                elapsed = 0;
            }

            mHiding = false;
            mStanding = false;
            tg.Draw(mSpriteAction);
        }

        void Launcher::ThrowStoneToLeft(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.2f) {
                math::NkRect2i r = {237 + 191 * i, 384, 105, 114};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            mHiding = false;
            mStanding = false;
            tg.Draw(mSpriteAction);
        }

        void Launcher::ThrowStoneToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= 0.2f) {
                math::NkRect2i r = {237 + 191 * i, 384, 105, 114};
                mSpriteAction.SetTextureRect(r);
                physics::NkRigidBody* b = PhyWorld.GetBody(mBodyId);
                mSpriteAction.SetPosition({b->position.x, b->position.y});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            mHiding = true;
            mStanding = false;
            tg.Draw(mSpriteAction);
        }

    }
}
