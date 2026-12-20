// =============================================================================
// Scenes.cpp — Implémentation de la classe abstraite Scene
// Projet : AN2-J11 — Les mangues du voisin
// =============================================================================

#include "Scene/Scenes/Scenes.h"
#include "Scene/SceneManager/SceneManager.h"

namespace nkentseu {

	Scene::Scene(IdentifiantScene identifiant, const NkString &nom)
		: mIdentifiant(identifiant), mNom(nom), mEstActive(false) {
	}

	void Scene::EnPause(GestionnaireScenes &gestionnaire) {
		(void)gestionnaire;
		mEstActive = false;
	}

	void Scene::ALaReprise(GestionnaireScenes &gestionnaire) {
		(void)gestionnaire;
		mEstActive = true;
	}

	IdentifiantScene Scene::ObtenirIdentifiant() const noexcept {
		return mIdentifiant;
	}

	const NkString &Scene::ObtenirNom() const noexcept {
		return mNom;
	}

	bool Scene::EstActive() const noexcept {
		return mEstActive;
	}

	void Scene::DefinirActive(bool active) noexcept {
		mEstActive = active;
	}

} // namespace nkentseu

