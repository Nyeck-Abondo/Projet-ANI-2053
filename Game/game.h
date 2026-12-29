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
            Light2D ml1;
            NkVector<math::NkSegment> mseg;
            world::Tree mT1;
            world::Alea mRand;
            threading::NkThread mPhysicThread;
            
            public:

            MissionMangue() : mT1(-100) {
                Config().height        =    1080;
                Config().width         =    1920;
                Config().resizable     =    false;
                Config().fenetre.fullscreen    =    true;
                Config().centered              =    true;
                
                ml1.GetCfg().type = LightType::CONE;
                
            }

            bool OnGuiInit() override;
            void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
            void OnTick(nkentseu::float32 deltaTime) override;
            
        };
    }


}
