## Architecture des modules

* **`Game`** : Point d'entrée principal qui assemble l'ensemble des modules et lance la boucle du jeu.
* **`SceneManager`** : Gère la navigation entre les différentes interfaces du jeu (écran-titre, sélection du personnage, choix de la difficulté et des niveaux).
* **`LevelManager`** : Assure la gestion, le chargement et la sélection des niveaux.
* **`WorldActor`** : Prend en charge le rendu graphique des entités du monde (l'arbre, les joueurs et le propriétaire).
* **`PhysicEngine`** : Simule la physique du jeu, incluant le mouvement des branches, la chute des objets (projectiles, mangues, feuilles), la dynamique du tissu du panier et la gestion des collisions (avec le sol, etc.).
* **`GameRules`** : Définit les contraintes de jeu ainsi que les conditions de victoire et de défaite.
* **`Network`** : Gère la découverte réseau et la synchronisation des déplacements des entités en multijoueur.

## Répartition des tâches

| Modules | Responsable |
| :--- | :--- 
| `Game` | NYECK 25P938  & NOUMSSI 25P915|
| `SceneManager` | NOUMSSI 25P915 |
| `LevelManager` | NOUMSSI 25P915 |
| `WorldActor` | NYECK 25P938 |
| `PhysicEngine` | NYECK 25P938 |
| `GameRules` | NOUMSSI 25P915 |
| `Network` | NYECK 25P938 |