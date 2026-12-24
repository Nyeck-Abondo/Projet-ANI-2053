#include "Launcher.h"

namespace nkentseu {
    namespace game {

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
            logger.Warn("[MISSIOM MANGUE] : creation de la sprite");
            return true;
        }

    }
}
