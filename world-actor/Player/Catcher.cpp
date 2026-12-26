#include "Catcher.h"

namespace nkentseu {
    namespace game {

        bool Catcher::LoadPlayerAssets(renderer::NkRenderTarget& tg) {
            if (!mPlayerImg.Load("ressources/catch.png", 4)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CHARGEMENT DE LA SPRITE DU LANCEUR");
                return false;
            }
            if (!mtex.LoadFromImage(*tg.GetRenderer(), mPlayerImg)) {
                logger.Error("[MISSIOM MANGUE] : ECHEC DE CREATION DE LA TEXTURE");
                return false;
            }
            mSprite.SetTexture(mtex);
            logger.Warn("[MISSIOM MANGUE] : creation de la sprite");
            return true;
        }

        void Catcher::PullBagToLeft (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {291 + 165 * i, 265,  95, 112};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({1800, 600});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Catcher::PullBagToRight (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {303 + 165 * i, 386,  95, 112};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({1800, 600});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }
    }
}
