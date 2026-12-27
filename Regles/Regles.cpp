#include "Regles.h"

namespace nkentseu {

	bool GameRules::VerifierImpactBranche(const math::NkVec2f &positionBranche,
										  const math::NkVec2f &positionPierre,
										  float32 seuil) noexcept {
		const float32 deltaX = math::NkFabs(positionBranche.x - positionPierre.x);
		const float32 deltaY = math::NkFabs(positionBranche.y - positionPierre.y);
		return (deltaX < seuil) && (deltaY < seuil);
	}

	void GameRules::AppliquerPenaliteMangueTombee(uint32 &scoreAttrapeur) noexcept {
		if (scoreAttrapeur > 0U) {
			--scoreAttrapeur;
		}
	}

	void GameRules::EvaluerHauteurProjectile(const math::NkVec2f &positionCaillou,
										   uint32 &scoreLanceur,
										   float32 plafondY) noexcept {
		if (positionCaillou.y > plafondY && scoreLanceur > 0U) {
			--scoreLanceur;
		}
	}

	void GameRules::MettreAJourDetection(const math::NkVec2f &positionCaillou,
										 const math::NkVec2f &positionMangue,
										 uint32 &detectionLanceur,
										 uint32 &detectionAttrapeur,
										 float32 seuilY,
										 float32 dureeBoostSecondes) noexcept {
		(void)dureeBoostSecondes;

		if (positionCaillou.y > seuilY && positionMangue.y > seuilY) {
			if (positionCaillou.y >= positionMangue.y) {
				++detectionLanceur;
			} else {
				++detectionAttrapeur;
			}
		}
	}

	bool GameRules::VerifierVictoire(uint32 scoreLanceur,
									 uint32 scoreAttrapeur,
									 uint32 objectifManguesNiveau,
									 uint32 detectionTotale) noexcept {
		return (scoreLanceur + scoreAttrapeur >= objectifManguesNiveau) && (detectionTotale == 0U);
	}

	bool GameRules::VerifierDefaite(uint32 detectionTotale,
									 uint32 seuilDetectionNiveau,
									 float32 tempsCourant,
									 float32 tempsMaxNiveau) noexcept {
		return (detectionTotale > seuilDetectionNiveau) || (tempsCourant > tempsMaxNiveau);
	}

} // namespace nkentseu