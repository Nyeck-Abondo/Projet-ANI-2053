#include "Stone.h"

namespace nkentseu {
    namespace game {

        Stone::Stone(math::NkVec2f pos) {
            SetPosition(pos);
            logger.Warn("Creation du caillou");
        }

        Stone::~Stone() {
        }

        bool Stone::LoadAssets(renderer::NkRenderTarget& tg) {
            NkImage img;
            if (!img.Load("ressources/caillou.png")) {
                logger.Error("Echec de chargement de l'image du caillou");
                return false;
            }
            if (!mTex.LoadFromImage(*tg.GetRenderer(), img)) {
                logger.Error("Echec de chargement de la texture");
                return false;
            }
            mSprite.SetTexture(mTex);
            return true;
        }

        void Stone::Draw(renderer::NkRenderTarget& tg) {
            physics::NkRigidBody& r = *PhyWorld.GetBody(mBodyId);
            if (attached) {
                r.position = mDef.position;
            }
            mSprite.SetPosition({r.position.x, r.position.y});
            mSprite.SetColor({104, 104, 105, 255});
            tg.Draw(mSprite);
        }

        void Stone::IniPhysicCoponent() {
            mCollShape = collision::NkShape::Box2D({mDef.position.x, mDef.position.y}, {22.f, 40.f});
            mBodyId = PhyWorld.CreateBody(mDef, mCollShape);
            logger.Warn("Creation d'un caillou");
        }

        void Stone::ComputeImpulse(math::NkVec2f dir, float32 intensity){
            dir.Normalize();
            dir *= intensity;
            physics::NkRigidBody& r = *PhyWorld.GetBody(mBodyId);
            r.ApplyImpulse({dir.x, dir.y, 0.f});
        }
        
        bool Stone::Vanished(float32 dt, uint32 ground) {
            static float32 count = 0.f;
            //si le caillou a touche le sol il commence a disparaitre
            for (auto& c : PhyWorld.ContactEnter()) {
                if (c.trigger == mBodyId && c.other == ground) {
                    mTouchGround = true;
                }
            }
            if (mTouchGround) {
                // on commence la reduction de l'Opacite
                count += dt;
                uint8 a = mSprite.GetColor().a;
                a -= (uint8)count;
                mSprite.SetColor({104, 104, 105, a});
                if (a == 0) {
                    return true;
                }
            }
            return false;
        }
    }
}
