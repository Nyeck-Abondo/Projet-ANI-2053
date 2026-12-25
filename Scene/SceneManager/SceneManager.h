#pragma once
// =============================================================================
// SceneManager.h — Gestionnaire de navigation entre les scènes du jeu
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "NKCore/NkTypes.h"
#include "./Scene/SceneType.h"
#include "../Scenes/Scenes.h"
#include "NKContainers/Associative/NkUnorderedMap.h"
#include "NKContainers/Sequential/NkVector.h"
#include "NKMemory/NkUniquePtr.h"

namespace nkentseu {

	/// Gère l'enregistrement et la pile de navigation des scènes.
	class GestionnaireScenes {
		public:
			GestionnaireScenes() = default;
			~GestionnaireScenes();

			GestionnaireScenes(const GestionnaireScenes &) = delete;
			GestionnaireScenes &operator=(const GestionnaireScenes &) = delete;

			/// Enregistre une scène disponible.
			bool EnregistrerScene(memory::NkUniquePtr<Scene> scene);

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

		private:
			Scene *TrouverScene(IdentifiantScene identifiant) const noexcept;
			void ActiverSceneSommet();

			NkUnorderedMap<int32, memory::NkUniquePtr<Scene>> mRegistre; // Scènes enregistrées
			NkVector<Scene *> mPileScenes;                                // Pile active des scènes
			EtatSelectionMenu mEtatSelection;                                // Choix menus et paramètres LAN
	};

} // namespace nkentseu