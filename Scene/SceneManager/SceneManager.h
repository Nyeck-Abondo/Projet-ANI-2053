#pragma once
// =============================================================================
// SceneManager.h — Gestionnaire de navigation entre les scènes du jeu
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "NKCore/NkTypes.h"
#include "Scene/Scenes/Scenes.h"
#include"NKContainers/Associative/NkUnorderedMap.h"
#include"NkVector.h"
#include"NkUniquePtr.h"
#include <memory>
#include <unordered_map>
#include <vector>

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

	/// Gère l'enregistrement et la pile de navigation des scènes.
	class GestionnaireScenes {
		public:
			GestionnaireScenes() = default;
			~GestionnaireScenes();

			GestionnaireScenes(const GestionnaireScenes &) = delete;
			GestionnaireScenes &operator=(const GestionnaireScenes &) = delete;

			/// Enregistre une scène disponible.
			bool EnregistrerScene(std::unique_ptr<Scene> scene);

			/// Désenregistre une scène par son identifiant.
			bool DesenregistrerScene(IdentifiantScene identifiant);

			/// Remplace la scène courante par une autre scène.
			bool ChangerScene(IdentifiantScene identifiant);

			/// Empile une scène par-dessus la scène courante.
			bool EmpilerScene(IdentifiantScene identifiant);

			/// Retire la scène au sommet de la pile.
			bool DepilerScene();

			/// Vide la pile de scènes.
			void ViderScenes();

			/// Met à jour la scène active.
			void MettreAJour(float32 deltaTemps);

			/// Affiche les scènes de la pile.
			void Afficher();

			Scene *ObtenirSceneCourante() const noexcept;
			bool PossedeScene(IdentifiantScene identifiant) const noexcept;
			uint32 ObtenirNombreScenes() const noexcept;

			EtatSelectionMenu &ObtenirEtatSelection() noexcept;
			const EtatSelectionMenu &ObtenirEtatSelection() const noexcept;

			void DefinirEstHoteLAN(bool estHote) noexcept;
			void DefinirAdresseHoteLAN(const NkString &adresse);
			void DefinirPersonnageChoisi(int32 identifiantPersonnage) noexcept;
			void DefinirRoleChoisi(RoleJoueur role) noexcept;
			void DefinirDifficulteChoisie(int32 difficulte) noexcept;
			void DefinirNiveauChoisi(int32 identifiantNiveau) noexcept;

		private:
			Scene *TrouverScene(IdentifiantScene identifiant) const noexcept;
			void ActiverSceneSommet();

			std::unordered_map<int32, std::unique_ptr<Scene>> mRegistre; // Scènes enregistrées
			std::vector<Scene *> mPileScenes;                              // Pile active des scènes
			EtatSelectionMenu mEtatSelection;                              // Choix menus et paramètres LAN
	};

} // namespace nkentseu