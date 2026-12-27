#include "game.h"

namespace nkentseu {

    namespace game {

        bool MissionMangue::OnGuiInit() {
            mSplah.PoserJeu("Mission Mangue");
            //chargements des assets

            if(mArbre.LoadAsset(Target(), "ressources/leaf.png")) {
                logger.Info("[APP] : CHARGEMENT ");
            }
            else {
                logger.Error("[APP] : IMPOSSIBLE DE CHARGER LA TEXTURE");
            }
            mA2.LoadAsset(Target(), "ressources/leaf.png");
            //construction de l'arbre (test visuel)
            mP1.LoadPlayerAssets(Target());
            mP1.InitPhysic();
            mP2.LoadPlayerAssets(Target());
            mP2.InitPhysic();
            mArbre.Build(math::NkVec2f(0.f, 0.f));
            mA2.Build(math::NkVec2f(4.f, 0.f));
            mA2.GenerateRenderData(mRand);
            mA2.InitializePhysicComponents();
            mArbre.GenerateRenderData(mRand);
            mArbre.InitializePhysicComponents();
            return true;
        }
        void MissionMangue::OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) {
            const nkentseu::renderer::NkLayoutInfo& info = Layout();
            if (!mSplah.Termine()) {
                mSplah.Dessiner(
                nkentseu::renderer::NkCanvasGuiApp::Gui().dl,
                nkentseu::renderer::NkCanvasGuiApp::FontTitle(),
                nkentseu::renderer::NkCanvasGuiApp::FontBody(),
                nkentseu::renderer::NkCanvasGuiApp::FontSmall(),
                {{0, 0}, nkentseu::renderer::NkCanvasGuiApp::Window().GetSize()}, LogoRihenTexId(),
                LogoCompletRihenTexId()
            );
                return;
            }

            const auto sz = Target().GetSize();
            renderer::NkTransform world;
            world.Translate(math::NkVec2f(0.5f * (float32)sz.x, (float32)sz.y - 40.f));
            world.Scale(math::NkVec2f(100.f, -100.f));
            renderer::NkRenderStates st(world);

            mArbre.DrawTreeBody(Target(), st);
            mArbre.DrawTreeLeaves(Target(), st);
            
            renderer::NkTransform world2;
            world2.Translate(math::NkVec2f(0.5f * (float32)sz.x + 400.f, (float32)sz.y - 40.f));   // 400 pixels à droite
            world2.Scale(math::NkVec2f(70.f, -70.f));                                              // plus petit : effet de profondeur
            renderer::NkRenderStates st2(world2);
            mA2.DrawTreeBody(Target(), st2);
            mA2.DrawTreeLeaves(Target(), st2);
        }

        void MissionMangue::OnTick(nkentseu::float32 deltaTime) {
            if (mSplah.Avancer(deltaTime)) {
                return;   
            }

            mPhysicThread.Start([&, this] (void*) {
                mArbre.UpdateGeomtrie(deltaTime);
                mA2.UpdateGeomtrie(deltaTime);
                PhyWorld.Step(deltaTime);
            });

            mRenderThread.Start([&, this] (void*) {
                mArbre.GenerateRenderData(mRand);
                mA2.GenerateRenderData(mRand);
            });
            if (mRenderThread.Joinable()) {
                mRenderThread.Join();
            }

            if (mPhysicThread.Joinable()) {
                mPhysicThread.Join();
            }
            
            mP1.WalkToLeft(Target(), deltaTime);
            mP2.WakeUp(Target(), deltaTime);
        }

    }


}
