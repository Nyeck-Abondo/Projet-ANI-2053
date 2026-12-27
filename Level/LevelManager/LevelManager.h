#pragma once
// =============================================================================
// LevelManager.h — Gestion, chargement et sélection des niveaux
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "NKCore/NkTypes.h"
#include "NKContainers/Associative/NkUnorderedMap.h"
#include "NKContainers/Sequential/NkVector.h"
#include "NKMemory/NkUniquePtr.h"
#include "../LevelType.h"

namespace nkentseu {

	class GestionnaireNiveaux {
		public:
			GestionnaireNiveaux() = default;
			~GestionnaireNiveaux() = default;

			GestionnaireNiveaux(const GestionnaireNiveaux &) = delete;
			GestionnaireNiveaux &operator=(const GestionnaireNiveaux &) = delete;

			bool EnregistrerNiveau(memory::NkUniquePtr<DefinitionNiveau> niveau);
			bool SelectionnerNiveau(int32 identifiant);
			bool ChargerNiveauCourant();
			void DechargerNiveauCourant();

			bool PossedeNiveau(int32 identifiant) const noexcept;
			int32 ObtenirIdentifiantCourant() const noexcept;
			EtatChargementNiveau ObtenirEtatChargement() const noexcept;
			const DefinitionNiveau *ObtenirNiveauActif() const noexcept;

		private:
			NkUnorderedMap<int32, memory::NkUniquePtr<DefinitionNiveau>> mCatalogue;
			NkVector<int32> mOrdreNiveaux;
			int32 mIdentifiantCourant = -1;
			DefinitionNiveau *mNiveauActif = nullptr;
			EtatChargementNiveau mEtat = EtatChargementNiveau::NonCharge;
	};

} // namespace nkentseu