#include "Light.h"

namespace nkentseu {
    namespace game {

        float32 Light2D::RayScope(int i, float32 begin, float32 end, const NkVector<math::NkSegment>& wall) {
            //calcul de l'angle du rayon
            float32 angle = begin + (end - begin) * i / mCfg.subdivision;
            math::NkVec2f rayDir = {math::NkCos(angle), math::NkSin(angle)};
            float32 bestScope = mCfg.scope;
            for (int k = 0; k < wall.Size() && mCfg.shadow; k++) {
                math::NkVec2f size = wall[k].points[1] - wall[k].points[0];
                math::NkVec2f w = wall[k].points[0] - mCfg.position;
                float32 det = rayDir.x * size.y - rayDir.y * size.x;
                if (det < 1.e-6f) {
                    continue;
                }
                float32 dist = (w.x * size.y - w.y * size.x) / det;
                float32 u = (w.x * rayDir.y - w.y * rayDir.x) / det;
                if (dist > 0 && u >= 0.f && u <= 1.f) {
                    bestScope = math::NkMin(bestScope, dist);
                }
            }
            return bestScope;
        }

        renderer::NkVertex Light2D::ComputeVertex(float32 begin, float32 end, int i, int j, float32 dist) {
            float32 angle = begin + (end - begin) * i / mCfg.subdivision;
            float32 t = dist * (float32)j / mCfg.ring / mCfg.scope;
            math::NkVec2f pos = {mCfg.position.x + math::NkCos(angle) * mCfg.scope * t, mCfg.position.y + math::NkSin(angle) * mCfg.scope * t};
            //calcul de l'Alpha
            math::NkColor c = mCfg.color;
            float32 fade = 1.f;

            if (mCfg.type == LightType::CONE && mCfg.edgeSoftness > 0.f) {
                float32 u = (float32)i / mCfg.subdivision;
                float32 bord = 1.f - math::NkFabs(2.f * u - 1.f);
                fade = math::NkMin(bord / mCfg.edgeSoftness, 1.f);
                fade = fade * fade * (3.f - 2.f * fade);
            }

            c.a = mCfg.color.a * math::NkPow(1.f - t, mCfg.mitigation) * fade;
            renderer::NkVertex v {pos.x, pos.y, 0, 0, c.r, c.g, c.b, c.a};
            return v;
        }

        void Light2D::BuildLight(float32 begin, float32 end, const NkVector<math::NkSegment>& wall) {
            //calcul des SOMMETS
            vertices.Clear();
            vertices.SetPrimitiveType(renderer::NkPrimitiveType::NK_TRIANGLES);
            for (int i = 0; i < mCfg.subdivision; i++) {
                float32 d0 = RayScope(i, begin, end, wall);
                float32 d1 = RayScope(i + 1, begin, end, wall);
                for (int j = 0; j < mCfg.ring; j++) {
                    renderer::NkVertex a  = ComputeVertex(begin, end, i, j, d0);
                    renderer::NkVertex b = ComputeVertex(begin, end, i, j + 1, d0);
                    renderer::NkVertex c = ComputeVertex(begin, end, i + 1, j + 1, d1);
                    renderer::NkVertex d = ComputeVertex(begin, end, i + 1, j, d1);
                    vertices.Append(a);
                    vertices.Append(b);
                    vertices.Append(c);
                    vertices.Append(a);
                    vertices.Append(c);
                    vertices.Append(d);
                }
            }
        }

        void Light2D::DrawLight(renderer::NkRenderTarget& tg) {
            renderer::NkRenderStates st;
            st.blendMode = renderer::NkBlendMode::NK_ADD;
            tg.Draw(vertices, st);
        }
    }
}