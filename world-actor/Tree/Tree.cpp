#include "Tree.h"

namespace world {

    uint32 Tree::NodeCount() const {
        uint32 total = 0;
        for (uint32 i = 0; i < (uint32)mBranches.Size(); ++i) {
            total += (uint32)mBranches[i].nodes.Size();
        }
        return total;
    }

    math::NkVec2f Tree::ComputeDirection(const ScafoldNode& current, float32 newLengh, Alea& rand) {
        //deviation random
        float32 deviation = rand.Centre(mConfig.deviation);
        math::NkVec2f rotation = Rotate(current.direction, deviation);
        //attraction
        float32 l = newLengh > 1e-3f ? newLengh : 1.e-3f;
        float32 force = 1 /l;
        math::NkVec2f result = rotation + mConfig.attraction * force;
        float32 len2 = result.Len();
        if (len2 < 1e-12f) {
            return rotation;
        }
        result.Normalize();
        return result;
    }

    bool Tree::ShouldSplit(uint32 node, uint32 level) {
        return node > 0 && mConfig.setpBetweenSplits > 0 && (node % mConfig.setpBetweenSplits) == 0
        && level < mConfig.maxLevel;
    }

    GrowthResult Tree::BranchGrowth(ScafoldBranch& sfBranch, Branch& b, uint32 indexB, Alea& rand) {
        GrowthResult r;
        Node current = b.nodes.Back();
        ScafoldNode scfn = sfBranch.nodes.Back();

        //la branche est termine quand elle devient trop fines
        if (current.width <= mConfig.thresholdWidth) {
            return r;
        }

        // sinon on lance la creation d4un nouveau Segment
        float32 nlengh = scfn.lengh * mConfig.lenghRatio;
        float32 nWidth = current.width * mConfig.widthRatio;
        math::NkVec2f vec = scfn.Vec();
        math::NkVec2f begin = current.pos + vec;

        // direction du segment Suivant
        math::NkVec2f dir = ComputeDirection(scfn, nlengh, rand);

        //remplissage de l'echaffaudage et de la pile de l'Arbre
        Node n;
        n.pos = begin;
        n.width = nWidth;
        b.nodes.PushBack(n);

        ScafoldNode ne;
        ne.direction = dir;
        ne.lengh = nlengh;
        ne.index = scfn.index + 1;
        sfBranch.nodes.PushBack(ne);

        uint32 nId = (uint32)(b.nodes.Size() - 1);

        //Eventuelles ramification
        if (ShouldSplit(nId, b.level)) {
            float32 childWidth = nWidth * mConfig.widthSplitRatio;
            if (childWidth > mConfig.thresholdWidth) {
                float32 angle = mConfig.angleSplit + rand.Centre(mConfig.variationSplit);
                if (rand.Proba(0.5f)) {
                    angle = -angle;
                }

                r.split = true;
                r.root = NodeId{indexB, nId};
                r.node.pos = begin;
                r.node.width = childWidth;
                r.scafNode.direction = Rotate(dir, angle);
                r.scafNode.lengh = nlengh * mConfig.lenghRatio;
                r.scafNode.index = 0;
                r.level = b.level + 1;
            }
        }
        return r;
    }

    bool Tree::TreeGrowth(ScafoldTree& scfTree, Alea& rand) {
        uint32 before = NodeCount();
        if (before >= mConfig.maxNode) {
            return false;
        }

        NkVector<GrowthResult> child;
        uint32 nBranche = (uint32)mBranches.Size();
        for (int i = 0; i < nBranche; i++) {
            GrowthResult r = BranchGrowth(scfTree.scfBranches[i], mBranches[i], i, rand);
            if (r.split)
            child.PushBack(r);
        }

        for (int i = 0; i < child.Size(); i++) {
            GrowthResult& r = child[i];

            Branch b;
            b.nodes.PushBack(r.node);
            b.level = r.level;
            b.hasParent = true;
            b.parentNode = r.root;
            mBranches.PushBack(b);

            ScafoldBranch sb;
            sb.nodes.PushBack(r.scafNode);
            scfTree.scfBranches.PushBack(sb); 
        }

        return NodeCount() > before;
    }

    void Tree::SetLeaves(Alea& rand) {
        const float32 DEUX_PI = 6.28318530718f;

        for (int i = 0; i < mBranches.Size(); i++) {
            Branch& br = mBranches[i];
            if (br.level < mConfig.minLevel) {
                continue;
            }
            int32 id = br.nodes.Size() - 1;
            int32 recul = 0;

            for (int j = 0; j < mConfig.leavesAverage; j++) {
                id -= recul;
                recul = j + 1;
                if (id < 0) {
                    break;
                }
                float32 angle = rand.Entre(0.f, DEUX_PI);

                Leaf l;
                l.anchor = NodeId{(uint32)i, (uint32)id};
                l.restDir =  math::NkVec2f(math::NkCos(angle), math::NkSin(angle));
                l.size = 1.f + mConfig.sizeVariation * (float32)j / (float32)mConfig.leavesAverage;
                l.teinte = rand.Unite();
                l.rappel = rand.Entre(1.f, 4.f);
                l.thresholdCouple = 0.4f + rand.Unite();
                mLeaves.PushBack(l);
            }
        }
    }

    void Tree::LeavesOnBranch(uint32 branch, NkVector<uint32>& leavesId) {
        for (int i = 0; i < mLeaves.Size(); i++) {
            if(mLeaves[i].anchor.branch == branch)
            leavesId.PushBack(i);
        }
    }


    void Tree::Build(const math::NkVec2f& base) {
        // 1. Repartir de zéro : Build peut être appelée plusieurs fois
        mBranches.Clear();   // nom à vérifier dans NkVector
        mLeaves.Clear();

        // 2. Deux flux aléatoires indépendants, dérivés de la même graine
        Alea growthRand(seed);
        Alea leavesRand(seed ^ 0xA5A5A5A5u);

        // 3. Le tronc : une branche de niveau 0, un seul nœud
        Node root;
        root.pos = base;
        root.width = mConfig.trunkWidth;

        Branch trunk;
        trunk.level = 0;
        trunk.hasParent = false;
        trunk.nodes.PushBack(root);
        mBranches.PushBack(trunk);

        //L'échafaudage : local
        ScafoldNode first;
        first.direction = math::NkVec2f(0.f, 1.f);
        first.lengh = mConfig.trunkLengh;
        first.index = 0;

        ScafoldBranch sfTrunk;
        sfTrunk.nodes.PushBack(first);

        ScafoldTree scaffold;
        scaffold.scfBranches.PushBack(sfTrunk);

        // Croissance avec un plafond de passes en plus du garde-fou de TreeGrowth
        for (uint32 pass = 0; pass < mConfig.maxNode; ++pass) {
            if (!TreeGrowth(scaffold, growthRand)) break;
        }

        SetLeaves(leavesRand);
    }


}