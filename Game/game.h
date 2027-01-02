#pragma once

#include "../world-actor/Tree/Tree.h"
#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKCanvas/App/NkCanvasSplash.h"
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkThread.h"
#include "../world-actor/Lights/Light.h"
#include "../world-actor/Player/Tools/Basket.h"

namespace nkentseu {

    namespace game {

        class MissionMangue : public renderer::NkCanvasGuiApp {
            private:
            renderer::NkCanvasSplash mSplah;
            
            NkVector<math::NkSegment> mseg;
            world::Tree mT1;
            world::Alea mRand;
            threading::NkThread mPhysicThread;
            renderer::NkRenderTexture mLightmap;
            NkUnorderedMap<NkString, Light2D> mLights;
            renderer::NkTexture mtex;
            Basket mBask;
            
            public:

            MissionMangue() : mT1(-100), mBask({700.f, 800.f}, {825.f, 800.f}) {
                Config().height        =    1080;
                Config().width         =    1920;
                Config().resizable     =    false;
                Config().fenetre.fullscreen    =    true;
                Config().centered              =    true;
                
                //mLights.Emplace("spot");
                mLights.Emplace("lune");
                //Light2D& ml1 = mLights["spot"];
                Light2D& lune = mLights["lune"];
                
                // ml1.GetCfg().opening = 6.28f;
                // ml1.GetCfg().intensity = 1.09f;
                // ml1.GetCfg().position = {1100.f, 650.f};
                // ml1.GetCfg().scope = 800.f;
                // ml1.GetCfg().mitigation = 9.f;
                // ml1.GetCfg().color = {255, 225, 145, 100};
                
                lune.GetCfg().type = LightType::DIRECTION;
                lune.GetCfg().color = {90, 91, 94, 10};
                lune.GetCfg().mitigation = 7.f;
                lune.GetCfg().direction = 1.2f;
                lune.GetCfg().subdivision = 512.f;
                lune.GetCfg().intensity = 4.f;
            }

            bool OnGuiInit() override;
            void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
            void OnTick(nkentseu::float32 deltaTime) override;
            bool OnKeyPress(const NkKeyPressEvent &event) override;
        };
    }


}
