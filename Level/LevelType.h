#pragma once
// =============================================================================
// LevelType.h — Types et helpers de configuration des niveaux
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "NKCore/NkTypes.h"
#include "NKContainers/Sequential/NkVector.h"

namespace nkentseu {

	enum class EtatChargementNiveau : uint8 {
		NonCharge = 0,
		Pret,
		Erreur
	};

	struct SpawnPoint {
		float32 x = 0.0f;
		float32 y = 0.0f;
	};

	struct DefinitionNiveau {
		int32 identifiant = 1;
		int32 difficulte = 1;
		uint32 objectifManguesMures = 10;
		float32 dureeSecondes = 120.0f;
		float32 graviteMangues = 9.81f;
		NkVector<SpawnPoint> spawnsJoueurs;
		SpawnPoint spawnProprietaire;
	};

	inline void AppliquerDifficulteNiveau(DefinitionNiveau &niveau, int32 difficulte) noexcept {
		niveau.difficulte = difficulte;
		if (difficulte <= 1) {
			niveau.objectifManguesMures = 10;
			niveau.dureeSecondes = 150.0f;
		} else if (difficulte == 2) {
			niveau.objectifManguesMures = 15;
			niveau.dureeSecondes = 120.0f;
		} else {
			niveau.objectifManguesMures = 20;
			niveau.dureeSecondes = 90.0f;
		}
	}

} // namespace nkentseu