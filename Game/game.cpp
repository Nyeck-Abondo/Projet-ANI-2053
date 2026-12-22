#include "game.h"

namespace game {

    bool MissionMangue::OnGuiInit() {
        //mSplah.PoserJeu("Mission Mangue");
        //chargemeny des assets

        if(mArbre.LoadAsset(Target(), "ressources/leaf.png")) {
            logger.Info("[APP] : CHARGEMEN ");
        }
        else {
            logger.Error("[APP] : IMPOSSIBLE DE CHARGER LA TEXTURE");
        }
        //construction de l'arbre (test visuel)
        mArbre.Build(math::NkVec2f(0.f, 0.f));
        mArbre.GenerateRenderData(mRand); 
        return true;
    }
    void MissionMangue::OnDraw(nkentseu::nkgui::NkGuiDrawList &dl) {
        // const nkentseu::renderer::NkLayoutInfo& info = Layout();
        // if (!mSplah.Termine()) {
            // mSplah.Dessiner(
            // nkentseu::renderer::NkCanvasGuiApp::Gui().dl,
            // nkentseu::renderer::NkCanvasGuiApp::FontTitle(),
            // nkentseu::renderer::NkCanvasGuiApp::FontBody(),
            // nkentseu::renderer::NkCanvasGuiApp::FontSmall(),
            // {{0, 0}, nkentseu::renderer::NkCanvasGuiApp::Window().GetSize()}, LogoRihenTexId(),
            // LogoCompletRihenTexId()
        // );
            // return;
        // }

    }
    void MissionMangue::OnTick(nkentseu::float32 deltaTime) {
        // if (mSplah.Avancer(deltaTime)) {
            // return;   
        // }
        const auto sz = Target().GetSize();
        renderer::NkTransform world;
        world.Translate(math::NkVec2f(0.5f * (float32)sz.x, (float32)sz.y - 40.f));   // pied du tronc : bas, au centre
        world.Scale(math::NkVec2f(100.f, -100.f));                                     // 100 px/m, Y retourné
        renderer::NkRenderStates st(world);

        mArbre.DrawTreeBody(Target(), st);
        mArbre.DrawTreeLeaves(Target(), st);
    }

}
