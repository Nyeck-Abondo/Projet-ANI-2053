// =============================================================================
// SceneManager.cpp — Implémentation du gestionnaire de navigation des scènes
// Projet : AN2-J11 — Les mangues du voisin (mode multijoueur LAN)
// =============================================================================

#include "Scene/SceneManager/SceneManager.h"

namespace nkentseu {

	GestionnaireScenes::~GestionnaireScenes() {
		ViderScenes();
	}

	bool GestionnaireScenes::EnregistrerScene(memory::NkUniquePtr<Scene> scene) {
		if (!scene) {
			return false;
		}
		const int32 cle = static_cast<int32>(scene->ObtenirIdentifiant());
		if (mRegistre.Find(cle) != nullptr) {
			return false;
		}
		mRegistre.Insert(cle, traits::NkMove(scene));
		return true;
	}

	bool GestionnaireScenes::DesenregistrerScene(IdentifiantScene identifiant) {
		const int32 cle = static_cast<int32>(identifiant);
		memory::NkUniquePtr<Scene> *entree = mRegistre.Find(cle);
		if (!entree) {
			return false;
		}

		Scene *cible = entree->Get();
		for (usize i = 0; i < mPileScenes.Size();) {
			if (mPileScenes[i] == cible) {
				if (cible->EstActive()) {
					cible->ALaSortie(*this);
					cible->DefinirActive(false);
				}
				mPileScenes.Erase(mPileScenes.Begin() + i);
			} else {
				++i;
			}
		}

		mRegistre.Erase(cle);
		ActiverSceneSommet();
		return true;
	}

	bool GestionnaireScenes::ChangerScene(IdentifiantScene identifiant) {
		Scene *prochaineScene = TrouverScene(identifiant);
		if (!prochaineScene) {
			return false;
		}

		ViderScenes();
		mPileScenes.PushBack(prochaineScene);
		if (!prochaineScene->AuDemarrage(*this)) {
			mPileScenes.PopBack();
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

		if (!mPileScenes.Empty()) {
			Scene *courante = mPileScenes.Back();
			if (courante == prochaineScene) {
				return true;
			}
			if (courante && courante->EstActive()) {
				courante->EnPause();
			}
		}

		mPileScenes.PushBack(prochaineScene);
		if (!prochaineScene->AuDemarrage(*this)) {
			mPileScenes.PopBack();
			ActiverSceneSommet();
			return false;
		}
		prochaineScene->DefinirActive(true);
		return true;
	}

	bool GestionnaireScenes::DepilerScene() {
		if (mPileScenes.Empty()) {
			return false;
		}

		Scene *sommet = mPileScenes.Back();
		mPileScenes.PopBack();
		if (sommet && sommet->EstActive()) {
			sommet->ALaSortie(*this);
			sommet->DefinirActive(false);
		}

		ActiverSceneSommet();
		return true;
	}

	void GestionnaireScenes::ViderScenes() {
		while (!mPileScenes.Empty()) {
			Scene *sommet = mPileScenes.Back();
			mPileScenes.PopBack();
			if (sommet && sommet->EstActive()) {
				sommet->ALaSortie(*this);
				sommet->DefinirActive(false);
			}
		}
	}

	void GestionnaireScenes::MettreAJour(float32 deltaTemps) {
		if (mPileScenes.Empty()) {
			return;
		}
		Scene *courante = mPileScenes.Back();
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
		if (mPileScenes.Empty()) {
			return nullptr;
		}
		return mPileScenes.Back();
	}

	bool GestionnaireScenes::PossedeScene(IdentifiantScene identifiant) const noexcept {
		return TrouverScene(identifiant) != nullptr;
	}

	uint32 GestionnaireScenes::ObtenirNombreScenes() const noexcept {
		return static_cast<uint32>(mPileScenes.Size());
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
		const memory::NkUniquePtr<Scene> *entree = mRegistre.Find(cle);
		if (!entree) {
			return nullptr;
		}
		return entree->Get();
	}

	void GestionnaireScenes::ActiverSceneSommet() {
		if (mPileScenes.Empty()) {
			return;
		}
		Scene *sommet = mPileScenes.Back();
		if (sommet && !sommet->EstActive()) {
			sommet->ALaReprise(*this);
		}
	}

} // namespace nkentseu