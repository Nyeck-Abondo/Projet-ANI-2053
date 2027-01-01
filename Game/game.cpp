#include "game.h"

namespace nkentseu {

    namespace game {

        bool MissionMangue::OnGuiInit() {
            mSplah.PoserJeu("Mission Mangue");
            //chargements des assets
            mT1.InitTree(Target(), mRand, "ressources/leaf.png");
            if (!mLightmap.Create(*Target().GetRenderer(), 1920, 1080)) {
                logger.Error("echec de creation de la lightmap");
                return false;
            }
            mBask.InitPhysicComponent();
            Light2D& lune = mLights["lune"];
            uint32 id = mLightmap.GetColorTextureGPUId();
            mtex.SetGPUId(id);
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
            Light2D& lune = mLights["lune"];
            Light2D& ml1 = mLights["spot"];

            mT1.DrawTree(Target(), st, world);
            mBask.Draw(Target());
            ml1.DrawLight(Target());
            Light2D::DrawLigthMap(Target(), mLightmap, mtex, mLights);
        }

        void MissionMangue::OnTick(nkentseu::float32 deltaTime) {
            if (mSplah.Avancer(deltaTime)) {
                return;   
            }
            Light2D& lune = mLights["lune"];
            Light2D& ml1 = mLights["spot"];
            const auto sz = Target().GetSize();
            renderer::NkTransform world;
            world.Translate(math::NkVec2f(0.5f * (float32)sz.x, (float32)sz.y - 40.f));
            world.Scale(math::NkVec2f(100.f, -100.f));
            renderer::NkRenderStates st(world);
            NkVector<math::NkSegment> murs = mseg;
            mPhysicThread.Start([&] (void*) {
                PhyWorld.Step(deltaTime);
                allParts2D.Pas(deltaTime, &PhyWorld);
                for (const auto& s : mT1.GetTreeSegments()) {
                    murs.PushBack({ st.transform.TransformPoint(s.points[0]),
                        st.transform.TransformPoint(s.points[1]) });
                }
                LightConfig& cfg = ml1.GetCfg();
                lune.BuildLight(murs);
                //ml1.BuildLight(murs, cfg.direction - cfg.opening * 0.5f,
                //cfg.direction + cfg.opening * 0.5f);
                mT1.AnimateWind(deltaTime);
                mT1.UpdateGeomtrie(deltaTime);
                mT1.GenerateRenderData(mRand);
            });
            if (mPhysicThread.Joinable()) {
                mPhysicThread.Join();
            }
        }
        
        bool MissionMangue::OnKeyPress(const NkKeyPressEvent &event) {
            if (event.GetKey() == NkKey::NK_ESCAPE) {
                mT1.GetAllMangoes()[0].Detach();
                logger.Warn("MANGYE 0 DOIT TOMBER !!!");
                return true;
            }
            return false;
        }

    }
}
