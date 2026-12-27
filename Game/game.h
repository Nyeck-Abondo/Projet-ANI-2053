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
            world::Tree mA2;
            world::Alea mRand;
            threading::NkThread mPhysicThread;
            threading::NkThread mRenderThread;
            
            //Test du player avec le sol
            Launcher mP1;
            Catcher mP2;
            uint32 mGroundId;
            physics::NkBodyDef gDef;
            collision::NkShape gShape;

            public:

            MissionMangue(): mArbre(-1), mA2(-200), mP1({800.f, 900.f}), mP2({1000.f, 900.f}) {
                Config().height        =    1080;
                Config().width         =    1920;
                Config().resizable     =    false;
                Config().fenetre.fullscreen    =    true;
                Config().centered              =    true;
                
                gDef.type = physics::NkBodyType::STATIC;
                gDef.position = {960.f, 1000.f, 0};
                gDef.flags = physics::NkBodyFlags::NK_BODY_NO_GRAVITY | physics::NkBodyFlags::NK_BODY_FIXED_ROT;
                gShape = collision::NkShape::Box2D({960.f, 1020.f}, {960.f, 15.f});
                mGroundId = PhyWorld.CreateBody(gDef, gShape);
            }

            bool OnGuiInit() override;
            void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
            void OnTick(nkentseu::float32 deltaTime) override;
            
        };
    }


}
