#pragma once

#define VENT_MIN -25.f
#define VENT_MAX 25.f
#define PERIODE 60.f

#include "NKMath/NKMath.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Resources/NkTexture.h"
#include "NKCanvas/Renderer/Core/NkVertexArray.h"
#include "NKPhysics/NKPhysics.h"
#include "NKLogger/NkLog.h"
#include "Growth.h"
#include "Random.h"
#include "Mangoes.h"

namespace nkentseu {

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
            physics::NkCorpsP2D body;
        };

        struct Leaf {
            NodeId anchor;
            math::NkVec2f restDir;
            float32 size = 1.f;
            float32 teinte = 1.5f;
            float32 rappel = 1.f;
            float32 cut = 1.f;
            float32 thresholdCouple;
        };

        struct TreeConfig {
            float32 trunkWidth = 0.55f;
            float32 widthRatio = 0.93f;
            float32 widthSplitRatio = 0.7f;
            float32 trunkLengh = 0.8f;
            float32 lenghRatio = 0.92f;
            float32 angleSplit = 0.8f;
            float32 deviation = 0.3f;
            float32 variationSplit = 0.3f;
            uint32 setpBetweenSplits = 3;
            uint32 maxLevel = 7;
            uint32 maxNode = 1100;
            math::NkVec2f attraction = math::NkVec2f(0.f, 0.02f);
            float32 thresholdWidth = 0.02f;
            math::NkColor branchColor = {59, 26, 2};
            float32 restStiffness = 60.f;      // raideur de rappel au niveau du tronc (1/s²)
            float32 restLevelRatio = 0.4f;

            //configuration des feuilles par branches
            uint32 leavesAverage = 40;
            uint32 minLevel = 1;
            float32 sizeVariation = 0.5f;
            float32 minRappel = 1.f;
            float32 maxRappel = 4.f;
            math::NkVec2f leafSize = {0.17f, 0.32f};
            math::NkColor leafColor = {34, 177, 76};
            
            //configuration des mangues par branches
            uint32 nbMangoes = 10;
            uint32 minMangoLevel = 2;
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

            //Rendu
            renderer::NkTexture mleafTex;
            NkVector<renderer::NkVertexArray> mBranchVertex;
            NkVector<math::NkSegment> mTreeSegment;
            NkVector<math::NkColor> mleavesCol;
            renderer::NkVertexArray mLeafVertex;
            NkImage leafImg;
            bool texLoadedOnce;

            //physiques
            NkVector<math::NkVec2f> mRestCentre;
            NkVector<float32> mRestK;
            float32 mWindTime = 0.f;
            
            //onjets de jeu
            NkVector<game::Mangoes> mMangoes;

            public:
            Tree (uint32 graine = 0)
            : seed(graine) {
                texLoadedOnce = false;
            }

            uint32 NodeCount() const;
            // methodes de croissance
            NKENTSEU_INLINE math::NkVec2f ComputeDirection(const ScafoldNode& current, float32 newLengh, Alea& rand);
            NKENTSEU_INLINE bool ShouldSplit(uint32 node, uint32 level);
            NKENTSEU_INLINE GrowthResult BranchGrowth(ScafoldBranch& sfBranch, Branch& b, uint32 indexB, Alea& rand);
            NKENTSEU_INLINE bool TreeGrowth(ScafoldTree& scfTree, Alea& rand);

            //traitement geometrique des feuilles
            void SetLeaves(Alea& rand);
            void SetMangoes(Alea& rand);
            void LeavesOnBranch(uint32 branch, NkVector<uint32>& leavesId);

            //contruciton
            void Build(const math::NkVec2f& base);
            void AddSegments(math::NkVec2f a, math::NkVec2f b) {
                mTreeSegment.PushBack({a, b});
            }
            //Rendu de l'Arbre
            void GenerateRenderData(Alea& rand);
            void DrawTreeBody(renderer::NkRenderTarget& rd, renderer::NkRenderStates& st);
            void DrawTreeLeaves(renderer::NkRenderTarget& rd, renderer::NkRenderStates& st);
            void DrawTree(renderer::NkRenderTarget& rd, renderer::NkRenderStates& st, const renderer::NkTransform& monde);
            bool LoadAsset(renderer::NkRenderTarget& rd, const char* path);
            void ComputeLeavesColors (Alea& rand);
            void InitTree(renderer::NkRenderTarget& rd, Alea& rand, const char* path);

            //Physique de l'Arbre
            /**
            * Initialise la liste des NkCorpsP2D et NkParticule2D pour leurs
            * donner une position initiale considere comme position de repos
            * Elle se lance après la première construction géométrique de l'arbre
            */
            void InitializePhysicComponents();
            void AnimateWind(float32 dt);
            void UpdateGeomtrie(float32 dt);

            // setters
            void SetSeed(uint32 s) { seed = s; }
            void SetConfig(TreeConfig& cfg) { mConfig = cfg; }

            //getters
            uint32 GetSeed() const { return seed; }
            NkVector<math::NkSegment>& GetTreeSegments() { return mTreeSegment; }
            const NkVector<Branch>& GetAllBranches() const { return mBranches; }
            const NkVector<Leaf>&   GetAllLeaves()   const { return mLeaves; }
            NkVector<game::Mangoes>& GetAllMangoes() { return mMangoes; }
        };

    }


}
