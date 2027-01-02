#include "NKPhysics/NKPhysics.h"
#include "NKMath/NKMath.h"

//==============================================
// AUTEUR : NYECK ABONDO
// LE SOLVEUR PHYSIQUE DE CORPS RIGIDE RESTE UN
// OBJET GLOBAL ACCESSIBLE DE TOUS ET N'EST POSSEDE
// PAR AUCUNE CLASSE DU JEU POUR NE PAS L'ALOURDIR
// SANS RAISONS
//=================================================

extern nkentseu::physics::NkPhysicsWorld PhyWorld;
extern nkentseu::physics::NkParticules2D allParts2D, mParts2D;