# 🥭 Mission Mangues

## 🎯 But du jeu
Remplir le bac de mangues pour atteindre le quota requis avant la fin du temps imparti, tout en évitant de se faire repérer par le propriétaire de l'arbre.

---

## 🎮 Mode de jeu
* **Multijoueur local (LAN)** : Coopération à 2 joueurs (un **Lanceur** qui vise les branches de l'arbre et un **Attrapeur** au sol avec le panier).

---

## 📜 Règles et Mécaniques
* **Récolte :** La mangue se décroche et tombe lorsque le lanceur touche la branche correspondante.
* **Score cumulé :** Les points des deux joueurs sont additionnés pour valider l'objectif du niveau.
* **Pénalités :**
  * Mangue tombée au sol = **-1 point** pour l'attrapeur.
  * Lancer raté = **-1 point** pour le lanceur.
* **Jauge de détection :** Tout lancer ou réception ratée fait augmenter le taux de détection du propriétaire pendant **5 secondes**.

---

## 🏆 Conditions de Victoire et de Défaite

| Issue | Conditions |
| :--- | :--- |
| **✅ Victoire** | Le quota de mangues (score cumulé) est atteint avant la fin du chronomètre **ET** aucune détection complète ne s'est produite. |
| **❌ Défaite** | Le propriétaire détecte un joueur (fin de partie immédiate) **OU** le temps est écoulé avec un nombre de mangues insuffisant. |

---

## **Ce que le sujet ajoute au minimum**
* **Physique avancée et interactive :** Simulation réaliste de la déformation du tissu du panier, du balancement des branches et de la chute des feuilles/projectiles (au-delà d'une simple chute verticale).
* **Découverte réseau automatique (LAN) :** Connexion fluide entre les deux joueurs sur le réseau local sans configuration manuelle complexe.
* **Système de furtivité dynamique :** Gestion d'une jauge de vigilance temporaire liée directement à la maladresse des joueurs.