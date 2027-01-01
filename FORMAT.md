# DESCRIPTION DU FORMAT DE SAUVEGARDE

Le format de sauvegarde du jeu **Mission Mangue** retiens un total de sept informations relatives au jeu. ce sont entre autre:

- Les lettres **MSMANGUES**. qui correspondent aux premiers octects lus et écris par le jeu. Tout fichiers binaire ne les présentant
pas au début n'est pas exploitable par le jeu vidéo
- LA position du personnage en `float32` pour chaque champs x, y et w du corps rigide qui le constitue
- Le **Score individuel de chaquue personnages**: c'est un `unit32` dû au score max dépassant souvent 1000 points. Toujours celui du lancuer - J1 avant celui
du eceptionniste
- Le **Temps restant** : en `uint8` le temps dépasse rarement plus de 200 secondes. Le jeu privilégie des parties courtes.
- **Deux octets vides**
- **Le nombre de mangues dans l'arbre**: sur un octets.

