#pragma once

#include "NKContainers/Sequential/NkVector.h"

namespace nkentseu {

    namespace world {

        class Alea {
            public:
            explicit Alea(uint32 graine = 1u) { Graine(graine); }
            void Graine(uint32 g) { mEtat = g ? g : 0x9E3779B9u; }

            float32 Unite() {
                mEtat ^= mEtat << 13;
                mEtat ^= mEtat >> 17;
                mEtat ^= mEtat << 5;
                return float32(mEtat >> 8) * (1.0f / 16777216.0f);
            }
            float32 Entre(float32 a, float32 b) { return a + Unite() * (b - a); }
            float32 Centre(float32 largeur)     { return Entre(-0.5f * largeur, 0.5f * largeur); }
            bool    Proba(float32 p)            { return Unite() < p; }
            private:
            uint32 mEtat;
        };

    }

}
