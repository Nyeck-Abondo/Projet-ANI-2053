#pragma once
// =============================================================================
// SceneType.h — Types et helpers de sélection de menus / LAN pour les scènes
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "NKCore/NkTypes.h"
#include "Scene/Scenes/Scenes.h"

namespace nkentseu {

	/// Choix effectués par les joueurs dans les menus (configuré pour le LAN).
	struct EtatSelectionMenu {
			ModeReseau modeReseau = ModeReseau::LAN;          // Mode LAN sur machines dédiées
			bool estHoteLAN = false;                          // Vrai si cette machine héberge la partie LAN
			NkString adresseHoteLAN;                          // Adresse IP / identifiant de l'hôte LAN
			int32 identifiantPersonnageChoisi = -1;            // Personnage sélectionné
			RoleJoueur roleChoisi = RoleJoueur::Aucun;         // Rôle sélectionné (lanceur, attrapeur, guetteur)
			int32 difficulteChoisie = 1;                       // Difficulté choisie
			int32 identifiantNiveauChoisi = 1;                // Niveau sélectionné
			uint32 objectifManguesMures = 10;                  // Mangues mûres à réunir dans le sac
	};

	inline void DefinirEstHoteLAN(EtatSelectionMenu &etat, bool estHote) noexcept {
		etat.modeReseau = ModeReseau::LAN;
		etat.estHoteLAN = estHote;
	}

	inline void DefinirAdresseHoteLAN(EtatSelectionMenu &etat, const NkString &adresse) {
		etat.modeReseau = ModeReseau::LAN;
		etat.adresseHoteLAN = adresse;
	}

	inline void DefinirPersonnageChoisi(EtatSelectionMenu &etat, int32 identifiantPersonnage) noexcept {
		etat.identifiantPersonnageChoisi = identifiantPersonnage;
	}

	inline void DefinirRoleChoisi(EtatSelectionMenu &etat, RoleJoueur role) noexcept {
		etat.roleChoisi = role;
	}

	inline void DefinirDifficulteChoisie(EtatSelectionMenu &etat, int32 difficulte) noexcept {
		etat.difficulteChoisie = difficulte;
	}

	inline void DefinirNiveauChoisi(EtatSelectionMenu &etat, int32 identifiantNiveau) noexcept {
		etat.identifiantNiveauChoisi = identifiantNiveau;
	}

} // namespace nkentseu