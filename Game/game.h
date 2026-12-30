#pragma once

#include "../world-actor/Tree/Tree.h"
#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKCanvas/App/NkCanvasSplash.h"
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkThread.h"
#include "../world-actor/Lights/Light.h"

namespace nkentseu {

    namespace game {

        class MissionMangue : public renderer::NkCanvasGuiApp {
            private:
            renderer::NkCanvasSplash mSplah;
            Light2D ml1, lune;
            NkVector<math::NkSegment> mseg;
            world::Tree mT1;
            world::Alea mRand;
            threading::NkThread mPhysicThread;
            renderer::NkRenderTexture mLightmap;
            
            public:

            MissionMangue() : mT1(-100) {
                Config().height        =    1080;
                Config().width         =    1920;
                Config().resizable     =    false;
                Config().fenetre.fullscreen    =    true;
                Config().centered              =    true;
                
                ml1.GetCfg().opening = 6.28f;
                ml1.GetCfg().intensity = 14.f;
                ml1.GetCfg().position = {1500.f, 600.f};
                ml1.GetCfg().scope = 500.f;
                ml1.GetCfg().mitigation = 5.f;
                
                lune.GetCfg().color = {147, 162, 213, 30};
                lune.GetCfg().mitigation = 7.f;
                lune.GetCfg().direction = 1.2f;
                lune.GetCfg().subdivision = 512.f;
                lune.GetCfg().intensity = 0.5f;
            }

            bool OnGuiInit() override;
            void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
            void OnTick(nkentseu::float32 deltaTime) override;
            
        };
    }


}
