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
		uint32 objectifManguesMures = 10U;
		float32 dureeSecondes = 120.0f;
		float32 graviteMangues = 9.81f;
		float32 seuilDetection = 100.0f;
		NkVector<SpawnPoint> spawnsJoueurs;
		SpawnPoint spawnProprietaire;
	};

	inline void AppliquerDifficulteNiveau(DefinitionNiveau &niveau, int32 difficulte) noexcept {
		niveau.difficulte = difficulte;
		if (difficulte <= 1) {
			niveau.objectifManguesMures = 10U;
			niveau.dureeSecondes = 150.0f;
			niveau.seuilDetection = 120.0f;
		} else if (difficulte == 2) {
			niveau.objectifManguesMures = 15U;
			niveau.dureeSecondes = 120.0f;
			niveau.seuilDetection = 100.0f;
		} else {
			niveau.objectifManguesMures = 20U;
			niveau.dureeSecondes = 90.0f;
			niveau.seuilDetection = 80.0f;
		}
	}

} // namespace nkentseu