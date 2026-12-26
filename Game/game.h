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
            
            //Test du player avec le sol
            Launcher mP1;
            physics::NkRigidBody mGroud;
            uint32 mGroundId;
            physics::NkBodyDef gDef;
            collision::NkShape gShape;

            public:

            MissionMangue(): mArbre(-1), mP1({800, 900}) {
                Config().height        =    1080;
                Config().width         =    1920;
                Config().resizable     =    false;
                Config().fenetre.fullscreen    =    true;
                Config().centered              =    true;
                
                gDef.type = physics::NkBodyType::DYNAMIC;
                gDef.position = {960.f, 1000.f, 0};
                gDef.flags = physics::NkBodyFlags::NK_BODY_NO_GRAVITY | physics::NkBodyFlags::NK_BODY_FIXED_ROT;
                gShape = collision::NkShape::Box2D({960.f, 15.f}, {960.f, 50.f});
                mGroundId = PhyWorld.CreateBody(gDef, gShape);
            }

            bool OnGuiInit() override;
            void OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) override;
            void OnTick(nkentseu::float32 deltaTime) override;
            
        };
    }


}
