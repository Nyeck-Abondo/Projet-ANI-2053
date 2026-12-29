#pragma once
// =============================================================================
// GameRules.h — Règles de gameplay, pénalités, furtivité (5s) et fin de manche
// Projet : AN2-J11 — Mission Mangues (LAN 2 joueurs)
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
		float32 jauge = 0.0f;                 // [0.0f .. seuilDetection]
		float32 timerBoostSecondes = 0.0f;    // Compte à rebours actif (5.0s max)
		float32 vitesseBaseParSec = 1.0f;
		float32 multiplicateurBoost = 2.5f;
		bool detectionComplete = false;
	};

	class GameRules {
		public:
			static constexpr float32 DUREE_BOOST_DETECTION_SEC = 5.0f;
			static constexpr float32 PLAFOND_PROJECTILE_Y = 1020.0f;

			// Récolte : impact pierre / branche
			static bool VerifierImpactBranche(const math::NkVec2f &positionBranche,
										   const math::NkVec2f &positionPierre,
										   float32 seuil = 32.0f) noexcept;

			// Pénalités
			static void AppliquerPenaliteMangueTombee(uint32 &scoreAttrapeur) noexcept;
			static void AppliquerPenaliteLancerRate(uint32 &scoreLanceur) noexcept;

			// Contrôle de hauteur (plafond 1020 px)
			static void EvaluerHauteurProjectile(const math::NkVec2f &positionCaillou,
										   uint32 &scoreLanceur,
										   float32 plafondY = PLAFOND_PROJECTILE_Y) noexcept;

			// Furtivité dynamique : déclenche le boost de 5s sur maladresse
			static void SignalerMaladresseDetection(EtatDetection &etat,
												   const math::NkVec2f &positionCaillou,
												   const math::NkVec2f &positionMangue,
												   bool receptionRatee,
												   float32 seuilY = PLAFOND_PROJECTILE_Y) noexcept;

			// Mise à jour par frame de la jauge + timer de 5s
			static void MettreAJourDetection(EtatDetection &etat,
										 float32 deltaTemps,
										 float32 seuilDetection) noexcept;

			// Conditions booléennes explicites
			static bool VerifierVictoire(uint32 scoreLanceur,
									 uint32 scoreAttrapeur,
									 uint32 objectifManguesNiveau,
									 float32 tempsRestant,
									 bool detectionComplete) noexcept;

			static bool VerifierDefaite(bool detectionComplete,
									 float32 tempsRestant) noexcept;

			// Évaluation consolidée pour Level::MettreAJour
			static EtatPartie EvaluerEtatPartie(uint32 scoreLanceur,
												uint32 scoreAttrapeur,
												uint32 objectifManguesNiveau,
												float32 tempsRestant,
												const EtatDetection &etatDetection) noexcept;
	};

} // namespace nkentseu