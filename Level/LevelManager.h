#pragma once

#include "Level.h"
#include "NKContainers/Associative/NkUnorderedMap.h"
#include "NKCore/NkTraits.h"
#include "NKMemory/NkUniquePtr.h"

namespace nkentseu {

	using FabriqueNiveau = memory::NkUniquePtr<Level> (*)(const DefinitionNiveau &);

	struct ConfigNiveauEnregistree {
		DefinitionNiveau definition;
		FabriqueNiveau fabrique = nullptr;
	};

	class LevelManager {
		public:
			int32 EnregistrerNiveau(const DefinitionNiveau &definition, FabriqueNiveau fabrique);
			bool ChargerNiveau(int32 identifiant, int32 difficulte = -1);
			void DechargerNiveauCourant() noexcept;

			int32 ObtenirIdCourant() const noexcept;
			EtatChargementNiveau ObtenirEtat() const noexcept;
			Level *ObtenirNiveauCourant() noexcept;
			const Level *ObtenirNiveauCourant() const noexcept;

		private:
			static inline int32 sProchainId = 1;

			NkUnorderedMap<int32, ConfigNiveauEnregistree> mCatalogue;
			memory::NkUniquePtr<Level> mNiveauCourant;
			int32 mIdCourant = -1;
			EtatChargementNiveau mEtat = EtatChargementNiveau::NonCharge;
	};

} // namespace nkentseu