#include "game.h"

namespace nkentseu {

    namespace game {

        bool MissionMangue::OnGuiInit() {
            mSplah.PoserJeu("Mission Mangue");
            //chargements des assets
            mT1.InitTree(Target(), mRand, "ressources/leaf.png");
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

            mT1.DrawTreeBody(Target(), st);
            mT1.DrawTreeLeaves(Target(), st);
            ml1.DrawLight(Target());
        }

        void MissionMangue::OnTick(nkentseu::float32 deltaTime) {
            if (mSplah.Avancer(deltaTime)) {
                return;   
            }
            ml1.GetCfg().type = LightType::CONE;
            const auto sz = Target().GetSize();
            renderer::NkTransform world;
            world.Translate(math::NkVec2f(0.5f * (float32)sz.x, (float32)sz.y - 40.f));
            world.Scale(math::NkVec2f(100.f, -100.f));
            renderer::NkRenderStates st(world);
            NkVector<math::NkSegment> murs = mseg;          // votre rectangle
            mPhysicThread.Start([&] (void*) {
                for (const auto& s : mT1.GetTreeSegments()) {
                    murs.PushBack({ st.transform.TransformPoint(s.points[0]),   // nom à adapter
                        st.transform.TransformPoint(s.points[1]) });
                }
                LightConfig& cfg = ml1.GetCfg();
                ml1.BuildLight(cfg.direction - cfg.opening * 0.5f,
                cfg.direction + cfg.opening * 0.5f, murs);
                mT1.UpdateGeomtrie(deltaTime);
                mT1.GenerateRenderData(mRand);
            });
            if (mPhysicThread.Joinable()) {
                mPhysicThread.Join();
            }
        }

    }
}
