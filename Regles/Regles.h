#pragma once
// =============================================================================
// GameRules.h — Règles ciblées Lanceur / Attrapeur (Mission Mangues)
// =============================================================================

#include "NKCore/NkTypes.h"
#include "NKMath/NkVec.h"

namespace nkentseu {

	enum class EtatPartie : uint8 {
		EnCours = 0,
		Victoire,
		DefaiteDetection,
		DefaiteTemps
	};

	struct EtatDetection {
		float32 jauge = 0.0f;
		float32 timerBoostSecondes = 0.0f;
		float32 vitesseBaseParSec = 1.0f;
		float32 multiplicateurBoost = 2.5f;
		bool detectionComplete = false;
	};

	class GameRules {
		public:
			static constexpr float32 DUREE_BOOST_DETECTION_SEC = 5.0f;
			static constexpr float32 PLAFOND_PROJECTILE_Y = 1020.0f;

			static bool VerifierImpactBranche(const math::NkVec2f &positionBranche,
										   const math::NkVec2f &positionPierre,
										   float32 seuil = 32.0f) noexcept;

			static void AppliquerPenaliteMangueTombee(uint32 &scoreAttrapeur) noexcept;
			static void AppliquerPenaliteLancerRate(uint32 &scoreLanceur) noexcept;

			static void EvaluerHauteurProjectile(const math::NkVec2f &positionCaillou,
										   uint32 &scoreLanceur,
										   float32 plafondY = PLAFOND_PROJECTILE_Y) noexcept;

			// Cas explicites : uniquement le Lanceur ou l'Attrapeur
			static void SignalerLancerRate(EtatDetection &etat,
										   uint32 &scoreLanceur,
										   const math::NkVec2f &positionCaillou,
										   float32 plafondY = PLAFOND_PROJECTILE_Y) noexcept;

			static void SignalerReceptionRatee(EtatDetection &etat,
											  uint32 &scoreAttrapeur) noexcept;

			static void MettreAJourDetection(EtatDetection &etat,
										 float32 deltaTemps,
										 float32 seuilDetection) noexcept;

			static bool VerifierVictoire(uint32 scoreLanceur,
									 uint32 scoreAttrapeur,
									 uint32 objectifManguesNiveau,
									 float32 tempsRestant,
									 bool detectionComplete) noexcept;

			static bool VerifierDefaite(bool detectionComplete,
									 float32 tempsRestant) noexcept;

			static EtatPartie EvaluerEtatPartie(uint32 scoreLanceur,
												uint32 scoreAttrapeur,
												uint32 objectifManguesNiveau,
												float32 tempsRestant,
												const EtatDetection &etatDetection) noexcept;
	};

} // namespace nkentseu