#pragma once

#include "NKCore/NkCore.h"
#include "NKMath/NkMath.h"
#include "NKCanvas/Renderer/Targets/NkRenderTexture.h"
#include "NKCanvas/Renderer/Core/NkVertexArray.h"

namespace nkentseu {
    
    namespace game {
        
        enum class LightType {
            CONE,
            PONCTUELLE,
            DIRECTION,
            COUNT
        };
        
        struct Light2D {
            float32 mitigation = 2.f;
            float32 scope = 300;
            math::NkColor color = {141, 148, 148, 240};
            float32 opening = 1.0472f;
            float32 direction = 0.2618f;
            float32 AdditiveHalo = 0.0f;
            bool shadow = true;
            math::NkVec2f position = {500.f, 700.f};
            LightType type = LightType::PONCTUELLE;
            renderer::NkVertexArray vertices;
            
            void BuildLight(float32 begin, float32 end, int subdivision, int ring) {
                //calcul des SOMMETS
                auto vertex = [&] (int i, int j) {
                    float32 angle = begin + (end - begin) * i / subdivision;
                    float32 t = (float32)j / ring;
                    math::NkVec2f pos = {position.x + math::NkCos(angle) * scope * t, position.y + math::NkSin(angle) * scope * t};
                    //calcul de l'Alpha
                    math::NkColor c = color;
                    c.a = color.a * math::NkPow(1.f - t, mitigation);
                    renderer::NkVertex v {pos.x, pos.y, 0, 0, c.r, c.g, c.b, c.a};
                    return v;
                };
                vertices.Clear();
                vertices.SetPrimitiveType(renderer::NkPrimitiveType::NK_TRIANGLES);
                for (int i = 0; i < subdivision; i++) {
                    for (int j = 0; j < ring; j++) {
                        renderer::NkVertex a  = vertex(i, j);
                        renderer::NkVertex b = vertex(i, j + 1);
                        renderer::NkVertex c = vertex(i + 1, j + 1);
                        renderer::NkVertex d = vertex(i + 1, j);
                        vertices.Append(a);
                        vertices.Append(b);
                        vertices.Append(c);
                        vertices.Append(a);
                        vertices.Append(c);
                        vertices.Append(d);
                    }
                }
            }
            
            void DrawLight(renderer::NkRenderTarget& tg) {
                renderer::NkRenderStates st;
                st.blendMode = renderer::NkBlendMode::NK_ADD;
                tg.Draw(vertices, st);
            }
        };
        
    }
    
}