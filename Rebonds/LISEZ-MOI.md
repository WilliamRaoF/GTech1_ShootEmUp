# Les quatre balises · Correction C++17

## Lancer avec Visual Studio 2026

1. Installe la charge **Développement Desktop en C++** et un SDK Windows.
2. Extrais le paquet de développement VC de **SDL 3.4.x**. Le chemin par défaut est **C:\Dev\SDL3**. Vérifie que ce dossier contient **include\SDL3\SDL.h**, **lib\x64\SDL3.lib** et **lib\x64\SDL3.dll**. Pour utiliser un autre emplacement, modifie la valeur de **SDL3Dir** dans **SDL3.props**. [Paquet officiel SDL 3.4.20 pour Visual C++](https://github.com/libsdl-org/SDL/releases/download/release-3.4.20/SDL3-devel-3.4.20-VC.zip)
3. Ouvre **LesQuatreBalises.slnx**, choisis **Debug | x64**, puis définis **Jeu** comme projet de démarrage. Lance avec **Ctrl+F5**. Le projet copie la DLL à côté de l’exécutable.
4. Pour les vérifications, définis **TestsJeu** comme projet de démarrage et lance-le en Debug. Il compile la physique et les règles à partir des mêmes sources que le jeu.

## Jouer

Déplace le joueur bleu avec les quatre flèches dans la zone délimitée. Approche-toi du palet orange et place-toi du côté opposé à la cible turquoise. Une ligne montre la direction du coup dès que le palet est à portée. Appuie sur **Espace** pour frapper. Le palet part du joueur vers la cible et peut rebondir sur les murs.

Récolte les **quatre balises dans l’ordre**. Après une prise, le palet revient dans la zone pour le coup suivant. Pendant la partie, le bouton **Rappeler le palet** ou la touche **R** le replace à l’arrêt au point de départ de la zone. Le joueur conserve sa position et ses prises.

**M** change le matériau du mur droit. **Échap** quitte le jeu. Après la quatrième balise, **Espace** recommence la partie.

## Retrouver la correction

| Fichiers dans Jeu | Responsabilité |
| --- | --- |
| main.cpp | Entrées et pas fixe de 1/120 s |
| jeu.hpp et jeu.cpp | Déplacement du joueur, frappe, rappel, score et victoire |
| piste.hpp et piste.cpp | Déplacement continu en deux dimensions et premier contact |
| materiau.hpp | Réponses polymorphes élastique, amortissante et absorbante |
| affichage.hpp et affichage.cpp | Disques, zone du joueur, bouton de rappel, ligne de frappe et informations de partie |

La piste calcule le premier instant de contact avec un mur ou la balise active. Après un choc, elle simule le temps restant. Le mur absorbant arrête le palet si la composante normale de sa vitesse est au plus de 100 px/s en valeur absolue. Un arrêt réarme immédiatement le tir au centre.
