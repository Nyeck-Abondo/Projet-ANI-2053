#pragma once

#include "NKMath/NKMath.h"
#include "Growth.h"
#include "Random.h"

namespace world {
    using namespace::nkentseu;

    struct Node {
        math::NkVec2f pos;
        float32 width = 1.f;
    };

    struct NodeId {
        uint32 branch = 0;
        uint32 node = 0;
    };

    struct Branch {
        NkVector<Node> nodes;
        uint32 level = 0;
        bool hasParent = false;
        NodeId parentNode;
    };

    struct Leaf {
        NodeId anchor;
        math::NkVec2f restDir;
        float32 size = 1.f;
        float32 teinte = 0.f;
        float32 rappel = 1.f;
        float32 cut = 1.f;
        float32 thresholdCouple;
    };

    struct TreeConfig {
        float32 trunkWidth;
        float32 widthRatio;
        float32 widthSplitRatio;
        float32 trunkLengh;
        float32 lenghRatio;
        float32 angleSplit;
        float32 deviation;
        float32 variationSplit;
        uint32 setpBetweenSplits = 5;
        uint32 maxLevel;
        uint32 maxNode;
        math::NkVec2f attraction;
        float32 thresholdWidth = 0.8f;

        //configuration des feuilles par branches
        uint32 leavesAverage = 15;
        uint32 minLevel = 1;
        float32 sizeVariation = 0.5f;
        float32 minRappel = 1.f;
        float32 maxRappel = 4.f;
    };

    //resultat de la croissance
    struct GrowthResult {
        bool split = false;
        Node node;
        ScafoldNode scafNode;
        uint32 level = 0;
        NodeId root;
    };

    class Tree {
        private:
        NkVector<Branch> mBranches;
        NkVector<Leaf> mLeaves;
        TreeConfig mConfig;
        uint32 seed = 0;

        public:
        Tree(const TreeConfig& cfg, uint32 graine = 0) : mConfig(cfg), seed(graine) {}
        
        uint32 NodeCount() const;
        // methodes de croissance
        math::NkVec2f ComputeDirection(const ScafoldNode& current, float32 newLengh, Alea& rand);
        NKENTSEU_INLINE bool ShouldSplit(uint32 node, uint32 level);
        NKENTSEU_INLINE GrowthResult BranchGrowth(ScafoldBranch& sfBranch, Branch& b, uint32 indexB, Alea& rand);
        NKENTSEU_INLINE bool TreeGrowth(ScafoldTree& scfTree, Alea& rand);
        
        //traitement geometrique des feuilles
        void SetLeaves(Alea& rand);
        void LeavesOnBranch(uint32 branch, NkVector<uint32>& leavesId);
        
        //contruciton
        void Build(const math::NkVec2f& base);
        
        //getters
        void SetSeed(uint32 s) { seed = s; }
        uint32 GetSeed() const { return seed; }
        const NkVector<Branch>& Branches() const { return mBranches; }
        const NkVector<Leaf>&   Leaves()   const { return mLeaves; }
    };

}