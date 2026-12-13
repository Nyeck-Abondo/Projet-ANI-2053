#pragma once
// =============================================================================
// Scene.h — Classe abstraite de base pour toutes les scènes du jeu
// Projet : AN2-J11 — Les mangues du voisin
// =============================================================================

#include "NKCore/NkTypes.h"

#if defined(__has_include)
#	if __has_include("NKContainers/NkString.h")
#		include "NKContainers/NkString.h"
#		define NK_SCENE_HAS_NKSTRING 1
#	elif __has_include("NKCore/NkString.h")
#		include "NKCore/NkString.h"
#		define NK_SCENE_HAS_NKSTRING 1
#	endif
#endif

#if !defined(NK_SCENE_HAS_NKSTRING)
#	include <string>
namespace nkentseu {
	using NkString = std::string;
}
#endif

namespace nkentseu {

	/// Identifiants des écrans et scènes du jeu.
	enum class IdentifiantScene : int32 {
		Aucune = 0,
		EcranTitre,
		SelectionPersonnage,
		ChoixDifficulte,
		ChoixNiveau,
		Partie,
		Pause,
		FinPartie
	};

	/// Rôle d'un joueur (duo ou trinôme avec guetteur).
	enum class RoleJoueur : int32 {
		Aucun = 0,
		Lanceur,
		Attrapeur,
		Guetteur
	};

	/// Mode réseau de la session (décision projet : réseau local LAN).
	enum class ModeReseau : int32 {
		Aucun = 0,
		LAN
	};

	class GestionnaireScenes;

	/// Classe abstraite représentant une scène du jeu.
	class Scene {
		public:
			Scene(IdentifiantScene identifiant, const NkString &nom);
			virtual ~Scene() = default;

			Scene(const Scene &) = delete;
			Scene &operator=(const Scene &) = delete;
			Scene(Scene &&) = default;
			Scene &operator=(Scene &&) = default;

			/// Appelé lorsque la scène devient active.
			virtual bool AuDemarrage(GestionnaireScenes &gestionnaire) = 0;

			/// Appelé lorsque la scène est quittée.
			virtual void ALaSortie(GestionnaireScenes &gestionnaire) = 0;

			/// Appelé lorsqu'une scène est empilée par-dessus.
			virtual void EnPause(GestionnaireScenes &gestionnaire);

			/// Appelé lorsque la scène redevient active au sommet de la pile.
			virtual void ALaReprise(GestionnaireScenes &gestionnaire);

			/// Met à jour la logique de la scène.
			virtual void MettreAJour(GestionnaireScenes &gestionnaire, float32 deltaTemps) = 0;

			/// Dessine la scène.
			virtual void Afficher(GestionnaireScenes &gestionnaire) = 0;

			IdentifiantScene ObtenirIdentifiant() const noexcept;
			const NkString &ObtenirNom() const noexcept;
			bool EstActive() const noexcept;
			void DefinirActive(bool active) noexcept;

		protected:
			IdentifiantScene mIdentifiant = IdentifiantScene::Aucune; // Identifiant de la scène
			NkString mNom;                                            // Nom de la scène
			bool mEstActive = false;                                  // État actif de la scène
	};

} // namespace nkentseu