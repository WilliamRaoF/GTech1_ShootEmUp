# Découvrir SDL 3.4 

Ton premier jeu tient dans une fenêtre de 800 × 600 pixels. Tu y guideras un carré orange vers trois balises turquoise. Pour y arriver, tu apprendras à ouvrir la fenêtre, à y dessiner, puis à faire réagir le carré au clavier.

**Pour commencer** · Un PC Windows x64, Visual Studio 2026 et quelques bases de C++ suffisent. Tu utiliseras des variables, des conditions et des boucles. À chaque atelier, essaie de prédire ce que tu verras à l’écran avant de lancer le programme.

## Au fil du cours

| Étape | Ce que tu obtiendras |
| --- | --- |
| Installer SDL | Un projet qui affiche la version de la bibliothèque |
| Ouvrir une fenêtre | Un fond qui change de couleur quand tu appuies sur Espace |
| Dessiner | Un carré centré, puis un drapeau composé de trois bandes |
| Se déplacer | Un carré qui répond aux flèches et accélère avec Maj |
| Réunir les pièces | Le jeu **Les trois balises**, avec victoire et nouvelle partie |

## 1. Installer SDL et préparer le projet

Ce parcours utilise **Windows x64, Visual Studio 2026, C++17 et SDL 3.4.20**. SDL s’occupe ici de trois tâches : ouvrir la fenêtre, dessiner son contenu et lire le clavier.

1. Dans **Visual Studio Installer**, clique sur **Modifier** pour ton installation de Visual Studio 2026. Coche **Développement Desktop en C++**, conserve les composants recommandés (compilateur MSVC et SDK Windows) et applique les modifications.
2. Télécharge [SDL3-devel-3.4.20-VC.zip depuis la publication officielle](https://github.com/libsdl-org/SDL/releases/download/release-3.4.20/SDL3-devel-3.4.20-VC.zip). Le suffixe `VC` désigne le paquet pour Visual C++. Extrais-le et place le dossier contenant `include` et `lib` dans `C:\Dev\SDL3`. Vérifie que tu peux ouvrir `C:\Dev\SDL3\include\SDL3\SDL.h` et que `C:\Dev\SDL3\lib\x64` contient `SDL3.lib` et `SDL3.dll`.
3. Dans Visual Studio, choisis **Créer un projet → Application console** avec les filtres **C++** et **Windows**. Nomme le projet `DecouverteSDL`. Dans l’Explorateur de solutions, renomme le fichier `.cpp` généré en `main.cpp`. Tu remplaceras son contenu à chaque chapitre : le projet doit contenir une seule fonction `main`.
4. Dans la barre d’outils, sélectionne **Debug** et **x64**. Fais un clic droit sur le **projet** `DecouverteSDL` puis **Propriétés**. En haut des propriétés, sélectionne **Toutes les configurations** et **x64** pour appliquer les réglages à Debug et Release.
5. Sous **Propriétés de configuration**, renseigne les champs ci-dessous. Dans les listes, **ajoute** la valeur en conservant les entrées héritées. Si tu as choisi un autre dossier, adapte les chemins partout, y compris dans la commande de copie.

| Rubrique | Champ | Valeur à ajouter ou à choisir |
| --- | --- | --- |
| C/C++ → Général | Autres répertoires Include | `C:\Dev\SDL3\include` |
| C/C++ → Langage | Norme du langage C++ | ISO C++17 (`/std:c++17`) |
| Éditeur de liens → Général | Répertoires de bibliothèques supplémentaires | `C:\Dev\SDL3\lib\x64` |
| Éditeur de liens → Entrée | Dépendances supplémentaires | `SDL3.lib` |
| Événements de build → Événement post-build | Ligne de commande | `copy /Y "C:\Dev\SDL3\lib\x64\SDL3.dll" "$(TargetDir)SDL3.dll"` |

Clique sur **Appliquer** puis **OK**. Ces trois types de fichiers interviennent à des moments différents : le compilateur lit les déclarations dans les `.h`, l’éditeur de liens utilise la `.lib` pour relier les appels à SDL, puis Windows charge la `.dll` quand tu démarres le programme. La commande post-build copie cette DLL à côté du fichier `.exe`.

### Vérifier l’installation

Remplace le contenu de `main.cpp` par ce test, puis appuie sur **Ctrl+F5** pour compiler et lancer le projet. La console doit afficher **SDL chargee : 3.4.20**. Le numéro provient de la DLL réellement chargée.

```cpp
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

int main(int, char**)
{
    const int version = SDL_GetVersion();
    std::cout << "SDL chargee : " << SDL_VERSIONNUM_MAJOR(version) << '.'
              << SDL_VERSIONNUM_MINOR(version) << '.'
              << SDL_VERSIONNUM_MICRO(version) << '\n';
    return 0;
}
```

### Atelier 1 · Du code source à la fenêtre de console

1. **Retrouver les fichiers.** Passe en Release x64, génère le projet et lance-le. Retrouve le chemin de l’exécutable dans **Affichage → Sortie → Génération**. Ouvre son dossier dans l’Explorateur Windows. Quels fichiers doivent voyager ensemble pour que le test retrouve SDL sur un autre poste équipé du runtime C++ approprié ?
2. **Provoquer une erreur de liaison.** Reviens en Debug x64. Dans les propriétés de **Debug uniquement**, remplace temporairement `SDL3.lib` par `SDL_absente.lib`. Régénère, relève la première erreur dans **Sortie** et identifie quel outil la signale. Rétablis `SDL3.lib`, puis régénère.
3. **Expliquer ton diagnostic.** Si la compilation échoue sur la ligne `#include`, quel chemin dois-tu vérifier ? Si la génération réussit mais que Windows réclame une DLL au lancement, quel dossier dois-tu ouvrir ?

## 2. Ouvrir une première fenêtre

Remplace le test par le programme suivant et relance avec **Ctrl+F5**. Tu dois voir une fenêtre bleu nuit de 800 × 600, que tu peux fermer avec la croix. `SDL_Window` représente la fenêtre du système. Le `SDL_Renderer` est l’objet auquel tu donnes les instructions de dessin.

```cpp
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int, char**)
{
    constexpr int largeur = 800;
    constexpr int hauteur = 600;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Decouverte SDL", largeur, hauteur,
                                     0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
        }
        if (!enCours) break;

        SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
        SDL_RenderClear(rendu);
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
```

### Lire une image de la boucle

 `SDL_PollEvent` récupère un événement en attente à chaque appel. La boucle intérieure les traite tous, même si plusieurs sont arrivés entre deux images. 

La croix produit `SDL_EVENT_QUIT`, ce qui permet de sortir et de libérer les ressources. 

Tant que la fenêtre reste ouverte, `SDL_RenderClear` remplit l’image avec la couleur choisie et `SDL_RenderPresent` l’affiche. La pause de 16 millisecondes limite l’activité du processeur.

**À essayer.** Les trois premières composantes règlent le rouge, le vert et le bleu de 0 à 255. Remplace `20, 30, 48` par `130, 30, 48`. Quelle couleur prévois-tu ? Relance pour vérifier.

### Atelier 2 · Un interrupteur pour la lumière

**Mission.** La fenêtre démarre bleu nuit. Une pression sur Espace passe au fond clair. Maintenir la touche doit laisser la couleur stable. Une deuxième pression revient au bleu nuit. Avant de coder, décide où conserver la couleur choisie et à quel moment elle doit changer.

**Observer avec Visual Studio.** Pose le curseur sur la ligne qui change le mode de couleur et appuie sur **F9** pour placer un point d’arrêt. Lance en Debug avec **F5**, donne le focus à la fenêtre SDL et presse Espace. Survole ta variable de mode pour lire sa valeur avant l’affectation. Appuie sur **F10** et relis-la. Retire le point d’arrêt avec F9 sur sa ligne, puis reprends avec F5. Essaie une pression longue puis deux pressions distinctes. Explique ce qui se passerait si tu redéclarais cette variable au début de chaque image. [Guide du débogueur C++](https://learn.microsoft.com/fr-fr/visualstudio/debugger/getting-started-with-the-debugger-cpp) · [Événements clavier SDL](https://wiki.libsdl.org/SDL3/SDL_KeyboardEvent)

## 3. Dessiner une première forme

Pour un carré de 64 pixels de côté, où placer le coin supérieur gauche pour centrer la forme ? Sur l’axe horizontal, il reste `800 − 64 = 736` pixels libres, soit 368 de chaque côté. Le même calcul donne 268 sur l’axe vertical. Le repère part du **coin supérieur gauche** : `x` augmente vers la droite et `y` vers le bas.

![Fenêtre de 800 × 600. Le carré est centré et son coin supérieur gauche est en (368, 268).][repere]

Dans ce nouveau `main.cpp`, repère les deux ajouts : le rectangle `carre` défini avant la boucle, puis son dessin entre l’effacement du fond et la présentation de l’image.

```cpp
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int, char**)
{
    constexpr int largeur = 800;
    constexpr int hauteur = 600;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Decouverte SDL", largeur, hauteur,
                                     0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_FRect carre{368.0f, 268.0f, 64.0f, 64.0f};

    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
        }
        if (!enCours) break;

        SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
        SDL_RenderClear(rendu);
        SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255);
        SDL_RenderFillRect(rendu, &carre);
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
```

**Résultat attendu.** Un carré orange apparaît au centre du fond bleu nuit. Les quatre champs de `SDL_FRect` sont, dans l’ordre, `x`, `y`, la largeur `w` et la hauteur `h`. L’appel `SDL_RenderFillRect(rendu, &carre)` reçoit l’adresse du rectangle et le remplit avec la couleur de dessin active.

**À essayer.** Remplace les quatre valeurs par `{0.0f, 0.0f, 120.0f, 40.0f}`. Avant de relancer, prédis où le rectangle apparaîtra et quel côté sera le plus long.

### Atelier 3 · Construire un drapeau à partir d’un point d’ancrage

**Cahier des charges.** Dessine au centre de la fenêtre un drapeau de 300 × 180 pixels, composé de trois bandes verticales de même largeur, bleue, blanche et rouge. Calcule d’abord sur papier le coin supérieur gauche du drapeau et les trois abscisses. Prévois ensuite comment garder les bandes jointives si la largeur totale passe à 360.

![Drapeau composé de trois bandes verticales de même largeur.][bandes]

**Réalisation.** Repars du carré du chapitre 3. Remplace sa déclaration par la géométrie du drapeau. Remplace ensuite les deux lignes qui colorent et dessinent le carré par le dessin des trois bandes. Garde un seul effacement au début de l’image et une seule présentation à la fin.

**Essais.** Passe de 300 à 360 pixels en modifiant une seule constante. Note les trois abscisses obtenues et vérifie que le drapeau reste centré. Ajoute ensuite un petit carré noir à cheval sur deux bandes. Dessine-le une fois avant les bandes, puis après. Dans quel cas peux-tu le voir et pourquoi ?

Enregistre ton travail. Le chapitre suivant repart du carré orange.

## 4. Déplacer la forme au clavier

Un déplacement continu demande de savoir si une flèche **est encore enfoncée** à chaque image. Après avoir traité les événements, on lit donc l’état du clavier avec `SDL_GetKeyboardState`. Si seule la flèche droite est enfoncée, `dx` vaut 1. Si seule la gauche est enfoncée, il vaut −1. Si les deux sont enfoncées ou relâchées, il vaut 0.

La distance parcourue vaut **vitesse × temps écoulé**. À 240 pixels par seconde, une image qui dure 0,016 seconde fait avancer le carré de 3,84 pixels. Les coordonnées décimales de `SDL_FRect` permettent de conserver cette fraction pour l’image suivante.

Remplace `main.cpp` par la version complète suivante. La position du carré vit **avant la boucle** pour que chaque image reparte de la position atteinte à l’image précédente.

```cpp
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <cmath>

int main(int, char**)
{
    constexpr int largeur = 800;
    constexpr int hauteur = 600;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Decouverte SDL", largeur, hauteur,
                                     0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_FRect carre{368.0f, 268.0f, 64.0f, 64.0f};
    constexpr float vitesse = 240.0f; // pixels par seconde
    Uint64 precedent = SDL_GetTicksNS();

    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;

        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
        const float longueur = std::sqrt(dx * dx + dy * dy);
        if (longueur > 0.0f) {
            carre.x += dx / longueur * vitesse * dt;
            carre.y += dy / longueur * vitesse * dt;
        }
        carre.x = std::clamp(carre.x, 0.0f, largeur - carre.w);
        carre.y = std::clamp(carre.y, 0.0f, hauteur - carre.h);

        SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
        SDL_RenderClear(rendu);
        SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255);
        SDL_RenderFillRect(rendu, &carre);
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
```

### Trois détails à observer en jouant

- **Une touche maintenue.** Clique dans la fenêtre, maintiens →, puis relâche. Le carré avance en continu, puis s’arrête. `dt` mesure le temps écoulé entre deux passages en secondes. On le plafonne à 0,05 seconde pour éviter un grand saut après une pause du débogueur.
- **Deux touches ensemble.** Maintiens ↑ et →. La direction `(1, −1)` a une longueur de √2. Diviser ses composantes par cette longueur conserve la même vitesse qu’en ligne droite.
- **Le bord droit.** Maintiens → jusqu’au bord. `std::clamp` borne `x` à `800 − 64 = 736` : le côté droit du carré touche alors le bord de la fenêtre. Le calcul vertical fonctionne de la même manière.

**Petit défi.** Place le carré à 20 pixels du coin supérieur gauche et double sa vitesse.

### Atelier 4 · Mesurer un déplacement

**Prévisions.** Pour chaque combinaison, note `dx`, `dy` et la distance parcourue en 25 ms à 240 pixels/s, loin des bords. Essaie successivement →, ↑ + →, puis ← + →.

| Touches | Direction avant normalisation | Déplacement attendu en 25 ms |
| --- | --- | --- |
| → | | |
| ↑ + → | | |
| ← + → | | |

![À vitesse égale, les déplacements horizontal et diagonal atteignent le même arc de cercle.][diagonale]

#### Expérience · La course des 480 pixels

1. Place le carré à `x = 20`. Après l’effacement du fond, dessine un repère vertical à `x = 500` avec un rectangle de largeur 2 et de hauteur 600. Choisis une couleur qui ressort sur le fond.
2. Prédis le temps de parcours en divisant la distance par la vitesse. Chronomètre ensuite le trajet jusqu’au passage du **bord gauche** du carré sur le repère.
3. Fais deux essais avec `SDL_Delay(16)`, puis deux avec `SDL_Delay(32)`. Compare la durée du trajet et la fluidité du mouvement.
4. Dans les deux lignes de déplacement, remplace temporairement `dt` par `0.016f`. Recommence avec les deux réglages. Lequel ralentit maintenant le carré ?

Rétablis `dt` et le délai de 16 ms avant le défi suivant.

**Défi.** Ajoute un sprint pendant que Maj gauche est maintenue. Le carré doit retrouver sa vitesse habituelle au relâchement et rester dans la fenêtre. Vise une vitesse doublée. Reprends le trajet chronométré et compare tes mesures.

## 5. Mini-projet · Les trois balises

**Ta mission.** Guide le carré orange vers trois balises turquoise, une à la fois. Lorsqu’il recouvre une partie de la balise, celle-ci disparaît et la suivante apparaît ailleurs. Après la troisième, le fond devient vert et toutes les balises disparaissent. Espace permet de recommencer. Repars du programme complet du chapitre 4, avec ses coordonnées et sa vitesse initiales.

| Travail | Comment vérifier |
| --- | --- |
| Dessine trois balises sur papier et choisis les données à mémoriser | Une variable indique quelle balise est active |
| Déclare les balises et dessine la première | Un seul rectangle turquoise apparaît |
| Écris et teste la détection de contact | Une balise change seulement quand les rectangles se recouvrent |
| Ajoute la victoire et la remise à zéro | Le fond devient vert après trois prises, Espace restaure la première balise |
| Joue deux parties et applique les tests ci-dessous | Toutes les étapes fonctionnent lors de la deuxième partie |

### Chercher la condition de contact

Une balise est prise lorsque les deux rectangles ont une surface en commun. Observe les trois dessins, puis écris une condition qui respecte cette règle.

![Le joueur orange et la balise turquoise sont séparés, puis bord à bord, puis se recouvrent dans la zone hachurée.][contact]

Sur papier, fixe la cible à `{100, 100, 30, 30}`. Prédis le résultat pour un joueur de 20 × 20 placé à `(80, 105)`, `(81, 105)`, puis `(81, 79)`.

### Tester une partie

1. Passe près de la première balise en laissant un espace visible : elle reste en place.
2. Traverse-la : la deuxième apparaît en bas à droite.
3. Presse Espace à mi-parcours et vérifie que le carré revient au centre et la première balise en haut à gauche.
4. Termine ensuite les trois prises. Sur fond vert, continue à bouger quelques secondes, puis relance avec Espace et termine une deuxième partie. Ferme enfin la fenêtre avec la croix.

## 6. Démonstration et bilan

Montre une partie à quelqu’un ou commente-la à voix haute. Indique l’instruction qui lit le clavier, celle qui change la position et celle qui affiche l’image. Pose un point d’arrêt sur la ligne qui enregistre une prise et vérifie qu’il est atteint exactement trois fois pendant une partie complète.

Réponds de mémoire aux trois questions suivantes.

1. Un camarade place `carre = depart;` au début de chaque image. Que verra-t-il en maintenant → ?
2. Un rectangle de 80 × 50 doit rester entièrement visible dans une fenêtre de 800 × 600. Quelles sont les valeurs maximales de `x` et `y` ?
3. Pourquoi utilise-t-on un événement pour recommencer la partie et l’état du clavier pour se déplacer ?

## Documentation officielle

- [Créer une application console C++ avec Visual Studio — Microsoft Learn](https://learn.microsoft.com/fr-fr/cpp/build/vscpp-step-1-create)
- [Téléchargements de SDL 3.4.20](https://github.com/libsdl-org/SDL/releases/tag/release-3.4.20)
- [Créer une fenêtre et son moteur de rendu](https://wiki.libsdl.org/SDL3/SDL_CreateWindowAndRenderer)
- [Dessiner un rectangle plein](https://wiki.libsdl.org/SDL3/SDL_RenderFillRect)
- [Lire l’état du clavier](https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState)
- [Mesurer le temps en nanosecondes](https://wiki.libsdl.org/SDL3/SDL_GetTicksNS)

[repere]: illustrations/repere.png
[bandes]: illustrations/bandes.png
[diagonale]: illustrations/diagonale.png
[contact]: illustrations/contact.png
