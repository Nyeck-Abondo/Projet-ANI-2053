#include "Mangoes.h"

namespace nkentseu {
    namespace game {

        Mangoes::Mangoes(math::NkVec2f pos) {
            mDef.position = {pos.x, pos.y, 0.f};
        }

        Mangoes::~Mangoes() {
        }

        bool Mangoes::LoadAssets(renderer::NkRenderTarget& tg, Mangoes& m) {
            NkImage img;
            if (!img.Load("ressources/mangue.png")) {
                logger.Error("Echec de chargement de l'image de la mangue");
                return false;
            }
            if (!mTex.LoadFromImage(*tg.GetRenderer(), img)) {
                logger.Error("Echec de chargement de la texture");
                return false;
            }
            m.mSprite.SetTexture(mTex);
            return true;
        }

        void Mangoes::Draw(renderer::NkRenderTarget& tg) {
            physics::NkRigidBody& r = *PhyWorld.GetBody(mBodyId);
            if (attached) {
                r.position = mDef.position;
            }
            mSprite.SetPosition({r.position.x, r.position.y});
            mSprite.SetColor({21, 133, 36, 255});
            tg.Draw(mSprite);
        }

        void Mangoes::IniPhysicCoponent() {
            mCollShape = collision::NkShape::Box2D({mDef.position.x, mDef.position.y}, {22.f, 40.f});
            mBodyId = PhyWorld.CreateBody(mDef, mCollShape);
            logger.Warn("Creation d'une mangue 🥭");
        }

    }
}
