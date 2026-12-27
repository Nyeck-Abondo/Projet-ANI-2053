#pragma once

#include "NKCore/NkTypes.h"
#include "NKMath/NkVec.h"

namespace nkentseu {

	class GameRules {
		public:
			static bool VerifierImpactBranche(const math::NkVec2f &positionBranche,
										   const math::NkVec2f &positionPierre,
										   float32 seuil = 32.0f) noexcept;

			static void AppliquerPenaliteMangueTombee(uint32 &scoreAttrapeur) noexcept;

			static void EvaluerHauteurProjectile(const math::NkVec2f &positionCaillou,
										   uint32 &scoreLanceur,
										   float32 plafondY = 1020.0f) noexcept;

			static void MettreAJourDetection(const math::NkVec2f &positionCaillou,
										 const math::NkVec2f &positionMangue,
										 uint32 &detectionLanceur,
										 uint32 &detectionAttrapeur,
										 float32 seuilY = 1020.0f,
										 float32 dureeBoostSecondes = 5.0f) noexcept;

			static bool VerifierVictoire(uint32 scoreLanceur,
									 uint32 scoreAttrapeur,
									 uint32 objectifManguesNiveau,
									 uint32 detectionTotale = 0) noexcept;

			static bool VerifierDefaite(uint32 detectionTotale,
									 uint32 seuilDetectionNiveau,
									 float32 tempsCourant,
									 float32 tempsMaxNiveau) noexcept;
	};

} // namespace nkentseu