#include "Tree.h"

namespace nkentseu {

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
                    recul = 1;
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

        void Tree::SetMangoes(Alea& rand) {
            NkVector<math::NkVec2u> places;
            for (int i = 0; i < mBranches.Size(); i++) {
                Branch& br = mBranches[i];
                if (br.level < mConfig.minLevel) {
                    continue;
                }
                for (uint32 j = 0; j < br.nodes.Size(); j++) {
                    places.PushBack({(uint32)i, j});
                }
            }
            uint32 nbPlace = places.Size() - 1;
            for (int j = 0; j < mConfig.nbMangoes && places.Size() > 0; j++) {
                uint32 b = rand.Entre(0, places.size() - 1);
                math::NkVec2u p = places[b];
                math::NkVec2f v = mBranches[p.x].nodes[p.y].pos;
                game::Mangoes m(v);
                m.SetAnchorId(p);
                mMangoes.PushBack(m);
                places[b] = places.Back();
                places.PopBack();
            }
        }

        void Tree::LeavesOnBranch(uint32 branch, NkVector<uint32>& leavesId) {
            for (int i = 0; i < mLeaves.Size(); i++) {
                if(mLeaves[i].anchor.branch == branch)
                leavesId.PushBack(i);
            }
        }


        void Tree::Build(const math::NkVec2f& base) {
            // Repartir de zéro : Build peut être appelée plusieurs fois
            mBranches.Clear();
            mLeaves.Clear();
            for (auto& m: mMangoes) {
                PhyWorld.DestroyBody(m.GetBodyId());
            }
            mMangoes.Clear();

            // Deux flux aléatoires indépendants, dérivés de la même graine
            Alea growthRand(seed);
            Alea leavesRand(seed ^ 0xA5A5A5A5u);
            Alea mangoesRand(seed ^ 0x55FF);

            // Le tronc : une branche de niveau 0, un seul nœud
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
            SetMangoes(mangoesRand);
        }

        //===========================================
        //    PHASE 2 : RENDU DE L'Arbre
        //===========================================
        void Tree::GenerateRenderData(Alea& rand) {
            mTreeSegment.Clear();
            // RENDU DES BRANCHES
            mBranchVertex.Clear();
            for (const auto& b : mBranches) {
                const uint32 nbNode = b.nodes.Size();
                mBranchVertex.EmplaceBack(renderer::NkPrimitiveType::NK_TRIANGLE_STRIP, nbNode * 2);

                for (uint32 i = 0; i < nbNode; i++) {
                    renderer::NkVertexArray& va = mBranchVertex.Back();
                    // recuperation du noeud courant et de son Suivant
                    const Node& n = b.nodes[i > 0 ? i - 1 : i];
                    const Node& next = b.nodes[i + 1 < nbNode ? i + 1 : i];
                    //vecteur direction entre les deux noeuds
                    AddSegments(n.pos, next.pos);
                    math::NkVec2f dir = next.pos - n.pos;
                    float32 width = n.width * 0.5f;
                    math::NkVec2f normal = dir.Normalized().Normal() * width;
                    //Vertex
                    math::NkVec2f pos = n.pos + normal;
                    math::NkColor c = mConfig.branchColor;
                    va[2 * i] = {pos.x, pos.y, 0, 0, (uint8)c.r, (uint8)c.g, (uint8)c.b, (uint8)c.a};
                    pos = n.pos - normal;
                    va[2 * i + 1] = {pos.x, pos.y, 0, 0, (uint8)c.r, (uint8)c.g, (uint8)c.b, (uint8)c.a};

                }
            }

            //RENDU DES FEUILLES
            mLeafVertex.SetPrimitiveType(renderer::NkPrimitiveType::NK_TRIANGLES);
            mLeafVertex.Clear();
            mLeafVertex.Resize(6 * (uint32)mLeaves.Size());

            const float32 vMin = 0.33f, vMax = 0.67f;
            uint32 k = 0;
            for (const Leaf& l : mLeaves) {
                const Branch& b = mBranches[l.anchor.branch];
                const Node& attach = b.nodes[l.anchor.node];
                const math::NkVec2f leafDir = l.restDir.Normalized();
                const math::NkVec2f dir    = leafDir * l.size * mConfig.leafSize.height;
                const math::NkVec2f nrmDir = leafDir.Normal() * l.size * mConfig.leafSize.width * 0.5f;

                const math::NkVec2f p1 = attach.pos + nrmDir;
                const math::NkVec2f p2 = attach.pos + nrmDir + dir;
                const math::NkVec2f p3 = attach.pos - nrmDir;
                const math::NkVec2f p4 = attach.pos - nrmDir + dir;

                math::NkColor col = mleavesCol[k];
                const renderer::NkVertex q1 = {p1.x, p1.y, 0.f, vMin, (uint8)col.r, (uint8)col.g, (uint8)col.b, (uint8)col.a};
                const renderer::NkVertex q2 = {p2.x, p2.y, 1.f, vMin, (uint8)col.r, (uint8)col.g, (uint8)col.b, (uint8)col.a};
                const renderer::NkVertex q3 = {p3.x, p3.y, 0.f, vMax, (uint8)col.r, (uint8)col.g, (uint8)col.b, (uint8)col.a};
                const renderer::NkVertex q4 = {p4.x, p4.y, 1.f, vMax, (uint8)col.r, (uint8)col.g, (uint8)col.b, (uint8)col.a};

                const uint32 o = 6 * k;
                mLeafVertex[o + 0] = q1;
                mLeafVertex[o + 1] = q2;
                mLeafVertex[o + 2] = q3;
                mLeafVertex[o + 3] = q2;
                mLeafVertex[o + 4] = q4;
                mLeafVertex[o + 5] = q3;
                ++k;
            }

            // POSITION DES MANGUES
            for (auto& m : mMangoes) {
                Branch& b = mBranches[m.GetAnchorId().x];
                Node& attach = b.nodes[m.GetAnchorId().y];
                math::NkVec2f pos = attach.pos;
                m.SetPosition(pos);
            }

        }

        void Tree::DrawTreeBody(renderer::NkRenderTarget& rd, renderer::NkRenderStates& st) {
            for (auto& b : mBranchVertex) {
                rd.Draw(b, st);
            }
        }

        void Tree::DrawTreeLeaves(renderer::NkRenderTarget& rd, renderer::NkRenderStates& st) {
            st.texture = &mleafTex;
            rd.Draw(mLeafVertex, st);
        }

        void Tree::DrawTree(renderer::NkRenderTarget& rd, renderer::NkRenderStates& st, const renderer::NkTransform& monde) {
            DrawTreeBody(rd, st);
            DrawTreeLeaves(rd, st);
            for (auto& m : mMangoes) {
                m.Draw(rd, monde);
            }
        }

        void Tree::ComputeLeavesColors (Alea& rand) {
            for (int i = 0; i < 6 * (uint32)mLeaves.Size(); i++) {
                uint8 factor = rand.Entre(97.f, 112.f);
                math::NkColor col = rand.Entre(80.f, 81.f) == 80.05f ?  mConfig.leafColor : math::NkColor{19, 97, 42, 255};
                mleavesCol.PushBack(math::NkColor{(uint8)col.r, (uint8)factor, (uint8)col.b, (uint8)col.a});
            }
        }

        bool Tree::LoadAsset(renderer::NkRenderTarget& rd, const char* path) {
            leafImg.LoadFromFile(path);
            for (auto&  m : mMangoes) {
                if (!game::Mangoes::LoadAssets(rd, m)) {
                    return false;
                }
            }
            if (!mleafTex.LoadFromImage(*rd.GetRenderer(), leafImg)) {
                return false;
            }
            return true;
        }

        void Tree::InitTree(renderer::NkRenderTarget& rd, Alea& rand, const char* path) {
            Build({0.f, 0.f});
            if (!LoadAsset(rd, path)) {
                logger.Error("[MISSION MANGUE] : echec de chargeent des assets de l'arbre");
            }
            ComputeLeavesColors(rand);
            InitializePhysicComponents();
        }

        //======================================================
        //PHASE 3 : PHYSIQUE DE L'ARBRE
        //======================================================

        void Tree::AnimateWind(float32 dt) {
            mWindTime += dt;
            if (mWindTime >= PERIODE) mWindTime -= PERIODE;

            const float32 a = 6.2831853f * (mWindTime + (float32)(seed % 60)) / PERIODE;
            const float32 rafale = 0.5f * math::NkSin(5.f * a) + 0.3f * math::NkSin(13.f * a) + 0.2f * math::NkSin(29.f * a);
            mParts2D.reglages.vent = VENT_MIN + (VENT_MAX - VENT_MIN) * (0.5f + 0.5f * rafale);
        }

        void Tree::InitializePhysicComponents() {
            //Composants de la MANGUE
            for (auto& m : mMangoes) {
                m.IniPhysicCoponent();
            }
            mParts2D.Vider();
            //Definiton des reglages
            mParts2D.reglages.vent = 17.5f;
            mParts2D.reglages.sousPas = 6;
            mParts2D.reglages.gravite = math::NkVec2f(0.f, 0.f);
            mParts2D.reglages.amortAir = 9.f;
            mParts2D.reglages.collisions = false;
            mParts2D.reglages.limites.actif = false;
            //pour chaque branches geometriques on cree une branche physique
            for (uint32 i = 0; i < mBranches.Size(); i++) {
                uint32 corpsId = mParts2D.NouveauCorps(physics::NkMateriauP2D::NK_GELEE);
                const Branch& b = mBranches[i];
                uint32 prev = 0;
                for (uint32 j = 0; j < b.nodes.Size(); j++) {
                    math::NkVec2f pos = b.nodes[j].pos;
                    uint32 pId = mParts2D.AjouterParticule(corpsId, pos, b.nodes[j].width / 2);
                    physics::NkParticule2D& p = mParts2D.particules[mParts2D.particules.Size() - 1];
                    p.repos = pos;
                    if (j > 0) {
                        mParts2D.AjouterLien(prev, pId, physics::NkGenreLien2D::NK_STRUCTURE);
                    }
                    prev = pId;
                }
                mParts2D.FinaliserCorps(corpsId);
                mRestCentre.PushBack(mParts2D.CentreCorps(corpsId));
                mRestK.PushBack(mConfig.restStiffness * math::NkPow(mConfig.restLevelRatio, (float32)b.level));

                //assignation des caracteiristiques importantes
                physics::NkCorpsP2D& c = mParts2D.corps[mParts2D.corps.Size() - 1];
                c.formeRaideur = 0.5f * math::NkPow(0.4f, (float32)mBranches[i].level);
                c.resistance = 5.4f;
                c.masseParticule = 5.f;
                c.amortissement = 0.8f;
                c.autoCollision = false;
            }
            // liens entre particule mère-fille
            auto dist = [&](uint32 a, uint32 c) {
                return (mParts2D.particules[a].pos - mParts2D.particules[c].pos).Len();
            };
            for (uint32 i = 1; i < mBranches.Size(); i++) {
                const Branch& b = mBranches[i];
                const physics::NkCorpsP2D& cf = mParts2D.corps[i];
                const physics::NkCorpsP2D& cm = mParts2D.corps[b.parentNode.branch];
                const uint32 k = b.parentNode.node;
                if (!b.hasParent || cf.nombre < 2 || k == 0) continue;
                const uint32 mother  = cm.debut + k;
                const uint32 neighbor = cm.debut + (k + 1 < cm.nombre ? k + 1 : k - 1);
                const uint32 c1  = cf.debut + 1;
                mParts2D.Relier(mother,  c1, dist(mother,  c1));
                mParts2D.Relier(neighbor, c1, dist(neighbor, c1));
            }

            mParts2D.BasculerEpingle(mParts2D.corps[0].debut);
        }

        void Tree::UpdateGeomtrie(float32 dt) {
            if (dt > 1.f / 60.f) dt = 1.f / 60.f;
            // chaque particule est rappelée vers sa position de repos
            for (uint32 i = 0; i < (uint32)mParts2D.corps.Size() && i < (uint32)mRestCentre.Size(); ++i) {
                const physics::NkCorpsP2D& c = mParts2D.corps[i];
                for (uint32 q = c.debut; q < c.debut + c.nombre; ++q) {
                    physics::NkParticule2D& p = mParts2D.particules[q];
                    if (p.epingle) continue;
                    const math::NkVec2f repos = mRestCentre[i] + p.repos;
                    p.vit += (repos - p.pos) * mRestK[i] * dt * 1.5f;
                }
            }
            mParts2D.Pas(dt);

            const uint32 nb = (uint32)mBranches.Size();
            for (uint32 i = 0; i < nb && i < (uint32)mParts2D.corps.Size(); ++i) {
                const physics::NkCorpsP2D& c = mParts2D.corps[i];
                Branch& br = mBranches[i];
                const uint32 n = (uint32)br.nodes.Size();
                for (uint32 k = 0; k < n && k < c.nombre; ++k) {
                    br.nodes[k].pos = mParts2D.particules[c.debut + k].pos;
                }
            }
            // la racine d'une fille reste collée au nœud de sa mère
            for (uint32 i = 1; i < nb; ++i) {
                Branch& br = mBranches[i];
                if (br.hasParent) br.nodes[0].pos = mBranches[br.parentNode.branch].nodes[br.parentNode.node].pos;
            }
        }

    }


}
