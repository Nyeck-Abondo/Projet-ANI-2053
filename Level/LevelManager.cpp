#include "LevelManager.h"

namespace nkentseu {

	int32 LevelManager::EnregistrerNiveau(const DefinitionNiveau &definition,
										  FabriqueNiveau fabrique) {
		if (fabrique == nullptr) {
			return -1;
		}

		const int32 id = (definition.identifiant > 0) ? definition.identifiant : sProchainId++;
		if (id >= sProchainId) {
			sProchainId = id + 1;
		}

		ConfigNiveauEnregistree config;
		config.definition = definition;
		config.definition.identifiant = id;
		config.fabrique = fabrique;

		mCatalogue.Insert(id, traits::NkMove(config));
		return id;
	}

	bool LevelManager::ChargerNiveau(int32 identifiant, int32 difficulte) {
		ConfigNiveauEnregistree *config = mCatalogue.Find(identifiant);
		if (config == nullptr || config->fabrique == nullptr) {
			DechargerNiveauCourant();
			mEtat = EtatChargementNiveau::Erreur;
			return false;
		}

		if (difficulte > 0) {
			AppliquerDifficulteNiveau(config->definition, difficulte);
		}

		DechargerNiveauCourant();
		mIdCourant = identifiant;

		memory::NkUniquePtr<Level> instance = config->fabrique(config->definition);
		if (!instance || !instance->Initialiser()) {
			mEtat = EtatChargementNiveau::Erreur;
			return false;
		}

		mNiveauCourant = traits::NkMove(instance);
		mEtat = EtatChargementNiveau::Pret;
		return true;
	}

	void LevelManager::DechargerNiveauCourant() noexcept {
		mNiveauCourant.Reset();
		mEtat = EtatChargementNiveau::NonCharge;
	}

	int32 LevelManager::ObtenirIdCourant() const noexcept {
		return mIdCourant;
	}

	EtatChargementNiveau LevelManager::ObtenirEtat() const noexcept {
		return mEtat;
	}

	Level *LevelManager::ObtenirNiveauCourant() noexcept {
		return mNiveauCourant.Get();
	}

	const Level *LevelManager::ObtenirNiveauCourant() const noexcept {
		return mNiveauCourant.Get();
	}

} // namespace nkentseu