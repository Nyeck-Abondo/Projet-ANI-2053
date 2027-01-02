#include "Level.h"

namespace nkentseu {

	Level::Level(const DefinitionNiveau &definition) noexcept
		: mDefinition(definition) {
		mTempsRestant = mDefinition.dureeSecondes;
	}

	bool Level::Initialiser() {
		Reinitialiser();
		mEstInitialise = true;
		return true;
	}

	void Level::Reinitialiser() {
		mScoreLanceur = 0U;
		mScoreAttrapeur = 0U;
		mDetectionLanceur = 0U;
		mDetectionAttrapeur = 0U;
		mTempsEcoule = 0.0f;
		mTempsRestant = mDefinition.dureeSecondes;
		mEtatManche = EtatManche::EnCours;
	}

	bool Level::SignalerImpactBranche(const math::NkVec2f &positionBranche,
									  const math::NkVec2f &positionPierre,
									  float32 seuil) noexcept {
		if (!mEstInitialise || EstTermine()) {
			return false;
		}
		return GameRules::VerifierImpactBranche(positionBranche, positionPierre, seuil);
	}

	void Level::SignalerMangueAttrapee() noexcept {
		if (!mEstInitialise || EstTermine()) {
			return;
		}
		++mScoreAttrapeur;
	}

	void Level::SignalerMangueTombee() noexcept {
		if (!mEstInitialise || EstTermine()) {
			return;
		}
		GameRules::AppliquerPenaliteMangueTombee(mScoreAttrapeur);
	}

	void Level::SignalerProjectile(const math::NkVec2f &positionCaillou,
								   const math::NkVec2f &positionMangue,
								   float32 plafondY,
								   float32 dureeBoostSecondes) noexcept {
		if (!mEstInitialise || EstTermine()) {
			return;
		}
		GameRules::EvaluerHauteurProjectile(positionCaillou, mScoreLanceur, plafondY);
		GameRules::MettreAJourDetection(
			positionCaillou,
			positionMangue,
			mDetectionLanceur,
			mDetectionAttrapeur,
			plafondY,
			dureeBoostSecondes);
	}

	void Level::MettreAJour(float32 deltaTemps) {
		if (!mEstInitialise || deltaTemps <= 0.0f) {
			return;
		}

		if (EstTermine()) {
			return;
		}

		mTempsEcoule += deltaTemps;
		mTempsRestant -= deltaTemps;
		if (mTempsRestant < 0.0f) {
			mTempsRestant = 0.0f;
		}

		MettreAJourActeurs(deltaTemps);

		const uint32 detectionTotale = ObtenirDetectionTotale();
		const uint32 seuilDetection = static_cast<uint32>(mDefinition.seuilDetection);

		if (GameRules::VerifierDefaite(detectionTotale, seuilDetection, mTempsEcoule, mDefinition.dureeSecondes)) {
			mEtatManche = EtatManche::Defaite;
			return;
		}

		if (GameRules::VerifierVictoire(mScoreLanceur, mScoreAttrapeur, mDefinition.objectifManguesMures, detectionTotale)) {
			mEtatManche = EtatManche::Victoire;
		}
	}

	void Level::Rendre() {
		if (!mEstInitialise) {
			return;
		}
		RendreActeurs();
		RendreHUD();
	}

	void Level::MettreAJourActeurs(float32 deltaTemps) { (void)deltaTemps; }
	void Level::RendreActeurs() {}
	void Level::RendreHUD() {}

	int32 Level::ObtenirIdentifiant() const noexcept { return mDefinition.identifiant; }
	const DefinitionNiveau &Level::ObtenirDefinition() const noexcept { return mDefinition; }
	bool Level::EstInitialise() const noexcept { return mEstInitialise; }
	bool Level::EstTermine() const noexcept { return mEtatManche != EtatManche::EnCours; }
	EtatManche Level::ObtenirEtatManche() const noexcept { return mEtatManche; }
	uint32 Level::ObtenirScoreCumule() const noexcept { return mScoreLanceur + mScoreAttrapeur; }
	uint32 Level::ObtenirDetectionTotale() const noexcept { return mDetectionLanceur + mDetectionAttrapeur; }
	float32 Level::ObtenirTempsRestant() const noexcept { return mTempsRestant; }

	ResumeFinManche Level::ObtenirResumeFinManche() const noexcept {
		ResumeFinManche resume;
		resume.identifiantNiveau = mDefinition.identifiant;
		resume.etat = mEtatManche;
		resume.scoreLanceur = mScoreLanceur;
		resume.scoreAttrapeur = mScoreAttrapeur;
		resume.scoreCumule = ObtenirScoreCumule();
		resume.objectifMangues = mDefinition.objectifManguesMures;
		resume.detectionLanceur = mDetectionLanceur;
		resume.detectionAttrapeur = mDetectionAttrapeur;
		resume.tempsRestant = mTempsRestant;
		return resume;
	}

} // namespace nkentseu