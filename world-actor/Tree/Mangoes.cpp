#include "Mangoes.h"

namespace nkentseu {
    namespace game {
        renderer::NkTexture Mangoes::mTex;

        Mangoes::Mangoes(math::NkVec2f pos) {
            mDef.position = {pos.x, pos.y, 0.f};
            mDef.gravityScale = 0.35f;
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

        void Mangoes::Draw(renderer::NkRenderTarget& tg, const renderer::NkTransform& monde) {
            physics::NkRigidBody& r = *PhyWorld.GetBody(mBodyId);
            if (attached) {
                r.position = mDef.position;
            }
            mSprite.SetPosition(monde.TransformPoint({r.position.x, r.position.y}));
            const auto t = mTex.GetSize();
            const float32 s = 50.f / (float32)t.y;
            mSprite.SetScale({s, s});
            mSprite.SetOrigin({t.x * 0.75f, 0.f});
            mSprite.SetColor({175, 184, 28, 255});
            tg.Draw(mSprite);
        }

        void Mangoes::IniPhysicCoponent() {
            mCollShape = collision::NkShape::Box2D({mDef.position.x, mDef.position.y}, {0.22f, 0.40f});
            mBodyId = PhyWorld.CreateBody(mDef, mCollShape);
            logger.Warn("Creation d'une mangue 🥭");
        }

    }
}
