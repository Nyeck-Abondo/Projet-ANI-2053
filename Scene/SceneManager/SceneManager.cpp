// =============================================================================
// SceneManager.cpp — Implémentation du gestionnaire de navigation des scènes
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "Scene/SceneManager/SceneManager.h"
#include <utility>

namespace nkentseu {

	GestionnaireScenes::~GestionnaireScenes() {
		ViderScenes();
	}

	bool GestionnaireScenes::EnregistrerScene(std::unique_ptr<Scene> scene) {
		if (!scene) {
			return false;
		}
		const int32 cle = static_cast<int32>(scene->ObtenirIdentifiant());
		if (mRegistre.find(cle) != mRegistre.end()) {
			return false;
		}
		mRegistre.emplace(cle, std::move(scene));
		return true;
	}

	bool GestionnaireScenes::DesenregistrerScene(IdentifiantScene identifiant) {
		const int32 cle = static_cast<int32>(identifiant);
		auto it = mRegistre.find(cle);
		if (it == mRegistre.end()) {
			return false;
		}

		Scene *cible = it->second.get();
		for (auto itPile = mPileScenes.begin(); itPile != mPileScenes.end();) {
			if (*itPile == cible) {
				if (cible->EstActive()) {
					cible->ALaSortie(*this);
					cible->DefinirActive(false);
				}
				itPile = mPileScenes.erase(itPile);
			} else {
				++itPile;
			}
		}

		mRegistre.erase(it);
		ActiverSceneSommet();
		return true;
	}

	bool GestionnaireScenes::ChangerScene(IdentifiantScene identifiant) {
		Scene *prochaineScene = TrouverScene(identifiant);
		if (!prochaineScene) {
			return false;
		}

		ViderScenes();
		mPileScenes.push_back(prochaineScene);
		if (!prochaineScene->AuDemarrage(*this)) {
			mPileScenes.pop_back();
			return false;
		}
		prochaineScene->DefinirActive(true);
		return true;
	}

	bool GestionnaireScenes::EmpilerScene(IdentifiantScene identifiant) {
		Scene *prochaineScene = TrouverScene(identifiant);
		if (!prochaineScene) {
			return false;
		}

		if (!mPileScenes.empty()) {
			Scene *courante = mPileScenes.back();
			if (courante == prochaineScene) {
				return true;
			}
			if (courante && courante->EstActive()) {
				courante->EnPause(*this);
			}
		}

		mPileScenes.push_back(prochaineScene);
		if (!prochaineScene->AuDemarrage(*this)) {
			mPileScenes.pop_back();
			ActiverSceneSommet();
			return false;
		}
		prochaineScene->DefinirActive(true);
		return true;
	}

	bool GestionnaireScenes::DepilerScene() {
		if (mPileScenes.empty()) {
			return false;
		}

		Scene *sommet = mPileScenes.back();
		mPileScenes.pop_back();
		if (sommet && sommet->EstActive()) {
			sommet->ALaSortie(*this);
			sommet->DefinirActive(false);
		}

		ActiverSceneSommet();
		return true;
	}

	void GestionnaireScenes::ViderScenes() {
		while (!mPileScenes.empty()) {
			Scene *sommet = mPileScenes.back();
			mPileScenes.pop_back();
			if (sommet && sommet->EstActive()) {
				sommet->ALaSortie(*this);
				sommet->DefinirActive(false);
			}
		}
	}

	void GestionnaireScenes::MettreAJour(float32 deltaTemps) {
		if (mPileScenes.empty()) {
			return;
		}
		Scene *courante = mPileScenes.back();
		if (courante && courante->EstActive()) {
			courante->MettreAJour(*this, deltaTemps);
		}
	}

	void GestionnaireScenes::Afficher() {
		for (Scene *scene : mPileScenes) {
			if (scene) {
				scene->Afficher(*this);
			}
		}
	}

	Scene *GestionnaireScenes::ObtenirSceneCourante() const noexcept {
		if (mPileScenes.empty()) {
			return nullptr;
		}
		return mPileScenes.back();
	}

	bool GestionnaireScenes::PossedeScene(IdentifiantScene identifiant) const noexcept {
		return TrouverScene(identifiant) != nullptr;
	}

	uint32 GestionnaireScenes::ObtenirNombreScenes() const noexcept {
		return static_cast<uint32>(mPileScenes.size());
	}

	EtatSelectionMenu &GestionnaireScenes::ObtenirEtatSelection() noexcept {
		return mEtatSelection;
	}

	const EtatSelectionMenu &GestionnaireScenes::ObtenirEtatSelection() const noexcept {
		return mEtatSelection;
	}

	void GestionnaireScenes::DefinirEstHoteLAN(bool estHote) noexcept {
		mEtatSelection.modeReseau = ModeReseau::LAN;
		mEtatSelection.estHoteLAN = estHote;
	}

	void GestionnaireScenes::DefinirAdresseHoteLAN(const NkString &adresse) {
		mEtatSelection.modeReseau = ModeReseau::LAN;
		mEtatSelection.adresseHoteLAN = adresse;
	}

	void GestionnaireScenes::DefinirPersonnageChoisi(int32 identifiantPersonnage) noexcept {
		mEtatSelection.identifiantPersonnageChoisi = identifiantPersonnage;
	}

	void GestionnaireScenes::DefinirRoleChoisi(RoleJoueur role) noexcept {
		mEtatSelection.roleChoisi = role;
	}

	void GestionnaireScenes::DefinirDifficulteChoisie(int32 difficulte) noexcept {
		mEtatSelection.difficulteChoisie = difficulte;
	}

	void GestionnaireScenes::DefinirNiveauChoisi(int32 identifiantNiveau) noexcept {
		mEtatSelection.identifiantNiveauChoisi = identifiantNiveau;
	}

	Scene *GestionnaireScenes::TrouverScene(IdentifiantScene identifiant) const noexcept {
		const int32 cle = static_cast<int32>(identifiant);
		auto it = mRegistre.find(cle);
		if (it == mRegistre.end()) {
			return nullptr;
		}
		return it->second.get();
	}

	void GestionnaireScenes::ActiverSceneSommet() {
		if (mPileScenes.empty()) {
			return;
		}
		Scene *sommet = mPileScenes.back();
		if (sommet && !sommet->EstActive()) {
			sommet->ALaReprise(*this);
		}
	}

} // namespace nkentseu