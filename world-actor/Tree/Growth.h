#pragma once

#include "NKMath/NKMath.h"
#include "NKContainers/Sequential/NkVector.h"

namespace nkentseu {

    namespace world {

        //helper de rotation
        inline math::NkVec2f Rotate(const math::NkVec2f& v, float32 a) {
            const float32 c = math::NkCos(a);
            const float32 s = math::NkSin(a);
            return math::NkVec2f(c * v.x - s * v.y,
            s * v.x + c * v.y);
        }

        //Echafaudage pour la construction de l'Arbre
        struct ScafoldNode {
            math::NkVec2f direction;
            float32 lengh;
            uint32 index;
            math::NkVec2f Vec() const { return direction * lengh; }
        };

        struct ScafoldBranch {
            NkVector<ScafoldNode> nodes;
        };

        struct ScafoldTree {
            NkVector<ScafoldBranch> scfBranches;
        };
    }


}
