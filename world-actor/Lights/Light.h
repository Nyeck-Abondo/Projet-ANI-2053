#pragma once

#include "NKCore/NKCore.h"
#include "NKMath/NKMath.h"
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

        struct LightConfig {
            float32 mitigation = 2.09f;
            float32 scope = 15.f;
            float32 intensity = 20.f;
            math::NkColor color = {51, 107, 148, 240};
            int subdivision = 256;
            int ring = 12;
            float32 opening = 1.0472f;
            float32 direction = 0.2618f;
            float32 AdditiveHalo = 0.0f;
            float32 edgeSoftness = 0.4f;
            bool shadow = true;
            math::NkVec2f position = {300.f, 300.f};
            LightType type = LightType::PONCTUELLE;
        };

        class Light2D {
            private:
            renderer::NkVertexArray vertices;
            renderer::NkTexture mLightTex;
            LightConfig mCfg;
            
            public:
            Light2D() = default;
            Light2D(LightConfig& cfg) : mCfg(cfg) {} 
            ~Light2D() {}

            float32 RayScope(int i, float32 begin, float32 end, const NkVector<math::NkSegment>& wall);
            renderer::NkVertex ComputeVertex(float32 begin, float32 end, int i, int j, float32 dist);
            void BuildLight(float32 begin, float32 end, const NkVector<math::NkSegment>& wall);
            
            //dessin de la light
            void DrawLight(renderer::NkRenderTarget& tg);
            static void DrawLigthMap(renderer::NkRenderTarget& tg, renderer::NkRenderTexture& tex, Light2D& l);
            void BuildDirectional(const NkVector<math::NkSegment>& wall);
            void AddToLightmap(renderer::NkIRenderer2D& r);
            //getters
            LightConfig& GetCfg() { return mCfg; }
            renderer::NkTexture& GetLightTexture() { return mLightTex; }
        };

    }

}