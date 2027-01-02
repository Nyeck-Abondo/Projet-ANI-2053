#pragma once
// =============================================================================
// Level.h — Instance vivante d'un niveau (acteurs, score, HUD, boucle)
// =============================================================================

#include "LevelType.h"
#include "NKMath/NkVec.h"
#include "../Regles/Regles.h"

namespace nkentseu {

	enum class EtatManche : uint8 {
		EnCours = 0,
		Victoire,
		Defaite
	};

	struct ResumeFinManche {
		int32 identifiantNiveau = -1;
		EtatManche etat = EtatManche::EnCours;
		uint32 scoreLanceur = 0U;
		uint32 scoreAttrapeur = 0U;
		uint32 scoreCumule = 0U;
		uint32 objectifMangues = 0U;
		uint32 detectionLanceur = 0U;
		uint32 detectionAttrapeur = 0U;
		float32 tempsRestant = 0.0f;
	};

	class Level {
		public:
			explicit Level(const DefinitionNiveau &definition) noexcept;
			virtual ~Level() = default;

			virtual bool Initialiser();
			virtual void MettreAJour(float32 deltaTemps);
			virtual void Rendre();
			virtual void Reinitialiser();

			// Événements de gameplay alignés sur GameRules
			bool SignalerImpactBranche(const math::NkVec2f &positionBranche,
									   const math::NkVec2f &positionPierre,
									   float32 seuil = 32.0f) noexcept;
			void SignalerMangueAttrapee() noexcept;
			void SignalerMangueTombee() noexcept;
			void SignalerProjectile(const math::NkVec2f &positionCaillou,
									const math::NkVec2f &positionMangue,
									float32 plafondY = 1020.0f,
									float32 dureeBoostSecondes = 5.0f) noexcept;

			// Accesseurs d'état et résumé
			int32 ObtenirIdentifiant() const noexcept;
			const DefinitionNiveau &ObtenirDefinition() const noexcept;
			bool EstInitialise() const noexcept;
			bool EstTermine() const noexcept;
			EtatManche ObtenirEtatManche() const noexcept;
			uint32 ObtenirScoreCumule() const noexcept;
			uint32 ObtenirDetectionTotale() const noexcept;
			float32 ObtenirTempsRestant() const noexcept;
			ResumeFinManche ObtenirResumeFinManche() const noexcept;

		protected:
			virtual void MettreAJourActeurs(float32 deltaTemps);
			virtual void RendreActeurs();
			virtual void RendreHUD();

			DefinitionNiveau mDefinition;
			EtatManche mEtatManche = EtatManche::EnCours;

			uint32 mScoreLanceur = 0U;
			uint32 mScoreAttrapeur = 0U;
			uint32 mDetectionLanceur = 0U;
			uint32 mDetectionAttrapeur = 0U;
			float32 mTempsEcoule = 0.0f;
			float32 mTempsRestant = 0.0f;
			bool mEstInitialise = false;
	};

} // namespace nkentseu