// =============================================================================
// GameRules.cpp — Implémentation ciblée Lanceur / Attrapeur
// =============================================================================

#include "Regles.h"

namespace nkentseu {

	namespace {
		inline float32 AbsF(float32 v) noexcept {
			return (v < 0.0f) ? -v : v;
		}
	} // namespace

	bool GameRules::VerifierImpactBranche(const math::NkVec2f &positionBranche,
										  const math::NkVec2f &positionPierre,
										  float32 seuil) noexcept {
		const float32 dx = AbsF(positionBranche.x - positionPierre.x);
		const float32 dy = AbsF(positionBranche.y - positionPierre.y);
		return (dx < seuil) && (dy < seuil);
	}

	void GameRules::AppliquerPenaliteMangueTombee(uint32 &scoreAttrapeur) noexcept {
		if (scoreAttrapeur > 0U) {
			--scoreAttrapeur;
		}
	}

	void GameRules::AppliquerPenaliteLancerRate(uint32 &scoreLanceur) noexcept {
		if (scoreLanceur > 0U) {
			--scoreLanceur;
		}
	}

	void GameRules::EvaluerHauteurProjectile(const math::NkVec2f &positionCaillou,
										   uint32 &scoreLanceur,
										   float32 plafondY) noexcept {
		if (positionCaillou.y > plafondY) {
			AppliquerPenaliteLancerRate(scoreLanceur);
		}
	}

	void GameRules::SignalerLancerRate(EtatDetection &etat,
									   uint32 &scoreLanceur,
									   const math::NkVec2f &positionCaillou,
									   float32 plafondY) noexcept {
		AppliquerPenaliteLancerRate(scoreLanceur);
		etat.timerBoostSecondes = DUREE_BOOST_DETECTION_SEC;
		if (positionCaillou.y > plafondY) {
			etat.jauge += 1.0f;
		}
	}

	void GameRules::SignalerReceptionRatee(EtatDetection &etat,
										   uint32 &scoreAttrapeur) noexcept {
		AppliquerPenaliteMangueTombee(scoreAttrapeur);
		etat.timerBoostSecondes = DUREE_BOOST_DETECTION_SEC;
	}

	void GameRules::MettreAJourDetection(EtatDetection &etat,
										 float32 deltaTemps,
										 float32 seuilDetection) noexcept {
		if (etat.detectionComplete || deltaTemps <= 0.0f) {
			return;
		}

		float32 vitesse = etat.vitesseBaseParSec;
		if (etat.timerBoostSecondes > 0.0f) {
			vitesse *= etat.multiplicateurBoost;
			etat.timerBoostSecondes -= deltaTemps;
			if (etat.timerBoostSecondes < 0.0f) {
				etat.timerBoostSecondes = 0.0f;
			}
		}

		etat.jauge += vitesse * deltaTemps;
		if (etat.jauge >= seuilDetection) {
			etat.jauge = seuilDetection;
			etat.detectionComplete = true;
		}
	}

	bool GameRules::VerifierVictoire(uint32 scoreLanceur,
									 uint32 scoreAttrapeur,
									 uint32 objectifManguesNiveau,
									 float32 tempsRestant,
									 bool detectionComplete) noexcept {
		const uint32 scoreCumule = scoreLanceur + scoreAttrapeur;
		return (scoreCumule >= objectifManguesNiveau) && (tempsRestant > 0.0f) && !detectionComplete;
	}

	bool GameRules::VerifierDefaite(bool detectionComplete,
									 float32 tempsRestant) noexcept {
		return detectionComplete || (tempsRestant <= 0.0f);
	}

	EtatPartie GameRules::EvaluerEtatPartie(uint32 scoreLanceur,
										   uint32 scoreAttrapeur,
										   uint32 objectifManguesNiveau,
										   float32 tempsRestant,
										   const EtatDetection &etatDetection) noexcept {
		if (etatDetection.detectionComplete) {
			return EtatPartie::DefaiteDetection;
		}
		if (VerifierVictoire(scoreLanceur, scoreAttrapeur, objectifManguesNiveau, tempsRestant, false)) {
			return EtatPartie::Victoire;
		}
		if (tempsRestant <= 0.0f) {
			return EtatPartie::DefaiteTemps;
		}
		return EtatPartie::EnCours;
	}

} // namespace nkentseu