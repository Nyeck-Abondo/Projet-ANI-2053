#include "Player.h"

namespace nkentseu {

    namespace game {

        void Player::JumpToLeft (renderer::NkRenderTarget& tg, float32& dt) {

        }

        void Player::RunToLeft (renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mPeriod) {
                math::NkRect2i r = {189 + 216 * i, 268, 100, 110};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({1800, 600});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Player::RunToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mPeriod) {
                math::NkRect2i r = {190 + 216 * i, 388,  99, 112};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({1800, 600});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Player::JumpToRight(renderer::NkRenderTarget& tg, float32 dt) {

        }

        void Player::WalkToLeft(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {203 + 216 * i,  17,  75, 117};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({1800, 600});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Player::WalkToRight(renderer::NkRenderTarget& tg, float32 dt) {
            static int32 i = 0;
            elapsed += dt;
            if (elapsed >= mWalkPeriod) {
                math::NkRect2i r = {201 + 216 * i, 141,  76, 118};
                mSprite.SetTextureRect(r);
                mSprite.SetPosition({1800, 600});
                i++;
                elapsed = 0;
            }
            if (i == 4) {
                i = 0;
            }
            tg.Draw(mSprite);
        }

        void Player::Hide(renderer::NkRenderTarget& tg, float32 dt) {

        }
    }

}
