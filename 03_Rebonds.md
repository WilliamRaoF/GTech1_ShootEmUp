# Exercice 3 · Rebonds : donner une matière aux murs

**C++17 · SDL 3.4 · Visual Studio 2026**

Un palet file vers le mur droit. Tu changes le matériau du mur juste avant l’impact. Le palet doit poursuivre sa course, toucher le mur, puis repartir ou s’immobiliser selon le matériau choisi. **Ta mission est de construire cette piste et de prouver que les rebonds restent corrects, même lorsque deux chocs surviennent entre deux images.**

Repars du projet organisé au cours 2. Réutilise sa fenêtre, ses événements et son projet de test. Tu peux représenter le palet par un carré pour observer son mouvement.

## La piste à réaliser

Les murs sont fixes, aux abscisses 0 et 800 pixels. Le palet a un rayon de 10 pixels. Au lancement, son centre est à 120 pixels du mur gauche et il part vers la droite à 360 pixels par seconde. Entre deux chocs, sa vitesse reste constante. Le contact se produit lorsque le bord du palet atteint le mur.

| Matériau | Comportement exigé au contact |
| --- | --- |
| Élastique | Le palet repart en sens inverse à la même vitesse. |
| Amortissant | Le palet repart en sens inverse et conserve 75 % de sa vitesse d’arrivée. |
| Absorbant | Jusqu’à 100 pixels par seconde inclus, le palet s’immobilise. Au-delà, il repart en sens inverse à la moitié de sa vitesse d’arrivée. |

Le mur gauche est élastique. Le mur droit est d’abord amortissant. La touche **M** permet de faire défiler les trois matériaux du mur droit pendant la partie. Une pression correspond à un changement. Rends le matériau actif identifiable, par exemple dans le titre de la fenêtre.

## 1. Prévoir un choc sur papier

Sur une piste de 800 pixels, place le centre du palet à 780 et donne-lui une vitesse de 200 pixels par seconde vers le mur amortissant de droite. Dessine sa trajectoire pendant un dixième de seconde.

- À quelle abscisse se trouve son centre au premier contact ?
- Quelle fraction du déplacement se déroule après le choc ?
- Où se trouve finalement le centre, et dans quel sens se déplace-t-il ?

Garde ta prédiction pour la comparer à ta simulation.

## 2. Rendre les matériaux interchangeables

Conçois une interface commune aux trois matériaux et utilise le **polymorphisme dynamique** pour choisir la réponse au choc. Applique le patron **Stratégie** : le même calcul de déplacement doit pouvoir utiliser chacun des trois matériaux.

Sur ton schéma de conception, indique qui possède le matériau actif et qui le consulte pendant un choc. Dans ton projet, vérifie que changer de matériau en plein trajet conserve la position et la vitesse du palet jusqu’au prochain impact.

## 3. Faire avancer la physique indépendamment de l’affichage

Utilise un pas de simulation fixe de 1/120 de seconde dans la démonstration SDL. Le nombre d’images affichées peut varier. La piste doit aussi pouvoir être testée avec une durée choisie, sans ouvrir de fenêtre.

Un impact peut avoir lieu avant la fin de la durée demandée. Ton résultat doit tenir compte de tout le temps restant, y compris si le palet atteint l’autre mur pendant ce temps. Vérifie également qu’un palet immobile contre un mur y reste sans bloquer la simulation.

## 4. Mettre la simulation à l’épreuve

Pour chaque essai, note **ta prédiction avant l’exécution**, le résultat mesuré et ton verdict. Une vitesse positive indique un mouvement vers la droite.

| Essai | Situation de départ | Ce que tu dois vérifier |
| --- | --- | --- |
| Choc amorti | Reprends le dessin de la première étape. | Compare la position et la vitesse finales à ta prédiction. |
| Deux impacts | Piste de 100 pixels, rayon de 10, centre à 50, vitesse de +200, deux murs élastiques. Simule 0,7 seconde. | Retrouve les deux instants de contact. Compare le résultat d’un seul appel à celui de sept appels de 0,1 seconde, avec une tolérance pour les décimales. |
| Seuil d’absorption | Fais arriver le palet contre un mur absorbant à 99, 100 puis 101 pixels par seconde. Recommence depuis l’autre côté en plaçant le matériau à gauche. | Relève le sens et la vitesse de sortie pour les six essais. |
| Changement en vol | Appuie sur M alors que le palet se dirige vers le mur droit. | Observe le palet au changement, puis au contact. À quel instant le nouveau matériau a-t-il un effet ? |
| Cadence d’affichage | Rejoue le même départ avec deux cadences de rendu différentes. | Compare la position après le même nombre de pas physiques. |

## À remettre

- Le projet Visual Studio avec la démonstration SDL et les tests de physique.
- Ton schéma de conception et ton croquis du premier choc.
- Ton tableau d’essais complété. Si une mesure diffère de ta prédiction, explique comment tu as identifié l’origine de l’écart.

**Pour la suite.** Conserve une version dans laquelle tu peux régler la largeur de la piste, la position initiale, la vitesse et les matériaux. Le cours 4 s’appuiera sur cette simulation pour construire un niveau jouable.
