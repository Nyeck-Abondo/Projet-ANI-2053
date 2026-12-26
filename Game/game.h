#pragma once

#include "../world-actor/Tree/Tree.h"
#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKCanvas/App/NkCanvasSplash.h"
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkThread.h"
#include "../world-actor/Player/Catcher.h"
#include "../world-actor/Player/Launcher.h"

namespace nkentseu {

    namespace game {

        class MissionMangue : public renderer::NkCanvasGuiApp {
            private:
            renderer::NkCanvasSplash mSplah;
            world::Tree mArbre;
            world::Alea mRand;
            threading::NkThread mPhysicThread;
            threading::NkThread mRenderThread;
            Launcher mP1;

            public:

            MissionMangue(): mArbre(-1) {
                Config().height        =    1080;
                Config().width         =    1920;
                Config().resizable     =    false;
                Config().fenetre.fullscreen    =    true;
                Config().centered              =    true;
            }

            bool OnGuiInit() override;
            void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
            void OnTick(nkentseu::float32 deltaTime) override;
        };
    }


}
