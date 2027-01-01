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

            float32 a = mCfg.color.a * mCfg.intensity * math::NkPow(1.f - t, mCfg.mitigation) * fade;
            c.a = (uint8)math::NkMin(a, 255.f);
            renderer::NkVertex v {pos.x, pos.y, 0, 0, c.r, c.g, c.b, c.a};
            return v;
        }

        void Light2D::AddToLightmap(renderer::NkIRenderer2D& r) {
            const uint32 n = vertices.GetVertexCount();
            if (n == 0) return;
            static NkVector<uint32> idx;
            idx.Resize(n);
            for (uint32 i = 0; i < n; ++i) idx[i] = i;
            r.SetBlendMode(renderer::NkBlendMode::NK_ADD);
            r.DrawVertices(&vertices[0], n, &idx[0], n, nullptr);
        }

        void Light2D::BuildLight(const NkVector<math::NkSegment>& wall, float32 begin, float32 end) {
            if (mCfg.type == LightType::DIRECTION) {
                BuildDirectional(wall);
                return;
            }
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

        void Light2D::DrawLigthMap(renderer::NkRenderTarget& tg, renderer::NkRenderTexture& tx, renderer::NkTexture& tex, NkUnorderedMap<NkString, Light2D>& ls) { 
            tx.Clear({105, 105, 105, 10});
            for (auto& [nom, li] : ls) {
                li.AddToLightmap(*tx.GetRenderer());
            }
            tx.Display();

            //remplissage du tableau de vertices a la taille de l'ECRAN
            renderer::NkVertexArray v(renderer::NkPrimitiveType::NK_TRIANGLE_STRIP);
            v.Append({0.f, 0.f, 0.f, 0.f, 255, 255, 255, 255});
            v.Append({1920.f, 0.f, 1.f, 0.f, 255, 255, 255, 255});
            v.Append({0.f, 1080.f, 0.f, 1.f, 255, 255, 255, 255});
            v.Append({1920.f, 1080.f, 1.f, 1.f, 255, 255, 255, 255});

            renderer::NkRenderStates st;
            st.blendMode = renderer::NkBlendMode::NK_MULTIPLY;
            st.texture = &tex;
            tg.Draw(v, st);
            for (auto& [nom, li] : ls) {
                li.DrawLight(tg);
            }
        }

        void Light2D::BuildDirectional(const NkVector<math::NkSegment>& wall) {
            const math::NkVec2f d = {math::NkCos(mCfg.direction), math::NkSin(mCfg.direction)};
            const math::NkVec2f p = {-d.y, d.x};           // perpendiculaire
            const math::NkVec2f centre = {960.f, 540.f};
            const float32 R = 1102.f;                      // demi-diagonale de l'écran
            math::NkColor c = mCfg.color;
            c.a = (uint8)math::NkMin(c.a * mCfg.intensity, 255.f);
            auto origine = [&] (int i) {
                return centre - d * R + p * (-R + 2.f * R * i / mCfg.subdivision);
            };
            auto impact = [&] (const math::NkVec2f& o) {
                float32 best = 2.f * R;
                for (int k = 0; k < wall.Size() && mCfg.shadow; k++) {
                    math::NkVec2f s = wall[k].points[1] - wall[k].points[0];
                    math::NkVec2f w = wall[k].points[0] - o;
                    float32 det = d.x * s.y - d.y * s.x;
                    if (math::NkFabs(det) < 1.e-6f) continue;
                    float32 dist = (w.x * s.y - w.y * s.x) / det;
                    float32 u = (w.x * d.y - w.y * d.x) / det;
                    if (dist > 0.f && u >= 0.f && u <= 1.f) best = math::NkMin(best, dist);
                }
                return o + d * best;
            };
            auto ajouter = [&] (const math::NkVec2f& q) {
                vertices.Append({q.x, q.y, 0, 0, c.r, c.g, c.b, c.a});
            };

            vertices.Clear();
            vertices.SetPrimitiveType(renderer::NkPrimitiveType::NK_TRIANGLES);
            math::NkVec2f o0 = origine(0), h0 = impact(o0);
            for (int i = 1; i <= mCfg.subdivision; i++) {
                math::NkVec2f o1 = origine(i), h1 = impact(o1);
                ajouter(o0); ajouter(h0); ajouter(h1);
                ajouter(o0); ajouter(h1); ajouter(o1);
                o0 = o1; h0 = h1;
            }
        }

    }
}