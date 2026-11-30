# Découvrir SDL 3.4 · Du fichier unique au projet

Dans **Les trois balises**, une pression sur Espace remet le carré au centre, et la dernière prise fait passer le fond au vert. Pour changer le point de départ du carré, faut-il toucher au clavier, au dessin ou aux règles du jeu ? Jusqu’ici, il fallait parcourir tout `main.cpp` pour le savoir. Dans cette suite, tu vas donner une adresse à chacune de ces décisions.

**Point de départ.** Reprends le projet console C++17 du premier cours sous Visual Studio 2026, avec SDL 3.4.x configurée en x64. Garde une copie de ton ancien `main.cpp` hors du projet. Les cinq fichiers ci-dessous constituent un exemple complet. Les exercices viennent ensuite.

## 1. Comprendre ce que voit le compilateur

Imagine que `main.cpp` rencontre l’appel `recommencer(jeu);`. Pour le compiler, C++ a besoin de connaître le nom de la fonction, son type de retour et le type de son paramètre. La **déclaration** lui fournit ces renseignements. La **définition** fournit le corps qui sera exécuté.

| Élément | Exemple | Ce qu’il apporte |
| --- | --- | --- |
| Déclaration dans un en-tête | `void recommencer(Jeu& jeu);` | La façon d’appeler la fonction |
| Définition dans un fichier source | `void recommencer(Jeu& jeu) { jeu = Jeu{}; }` | Le comportement de la fonction |
| Appel depuis un autre fichier source | `recommencer(jeu);` | Le moment où ce comportement est utilisé |

La directive `#include "jeu.hpp"` fait lire le contenu de l’en-tête à l’endroit de l’inclusion. Chaque `.cpp`, avec les en-têtes qu’il inclut, est compilé séparément en fichier objet. L’**éditeur de liens** assemble ensuite les objets et les bibliothèques pour produire l’exécutable. Ainsi, `main.cpp` peut appeler une fonction définie dans `jeu.cpp`.

```mermaid
flowchart TD
    H["jeu.hpp"] --> M["Compilation de main.cpp"]
    H --> J["Compilation de jeu.cpp"]
    M --> OM["main.obj"]
    J --> OJ["jeu.obj"]
    OM --> L["Édition de liens"]
    OJ --> L
    A["affichage.obj et SDL3.lib"] --> L
    L --> E["DecouverteSDL.exe"]
```

**Comment choisir une inclusion ?** Écris `#include "jeu.hpp"` pour un fichier du projet, et par exemple `#include <array>` ou `#include <SDL3/SDL.h>` pour une bibliothèque. L’en-tête doit inclure lui-même ce dont ses déclarations ont besoin. Chaque `.cpp` du projet est déjà compilé séparément : inclure un `.cpp` dans un autre risquerait de fournir deux définitions de la même fonction à l’éditeur de liens.

## 2. Créer les fichiers dans Visual Studio

1. Dans l’**Explorateur de solutions**, fais un clic droit sur le **projet C++** qui contient `main.cpp`, puis choisis **Ajouter → Nouvel élément**.
2. Choisis un fichier d’en-tête et saisis le nom complet **jeu.hpp**. Crée aussi **affichage.hpp**. Pour les sources, choisis **Fichier C++ (.cpp)** et crée **jeu.cpp** et **affichage.cpp**. Le fichier **main.cpp** existe déjà.
3. Place les cinq fichiers dans le même dossier sur le disque pour cet atelier. Les rubriques « Fichiers sources » et « Fichiers d’en-tête » de Visual Studio sont des filtres d’affichage. La propriété **Chemin d’accès complet** du fichier te permet de vérifier son emplacement réel.
4. Si tu as créé un fichier dans l’Explorateur Windows, utilise **Ajouter → Élément existant** pour le rattacher au projet. Vérifie la présence des trois fichiers source dans le projet, avec une seule fonction `main`.

| Fichier | Sa responsabilité | Quand l’ouvrir |
| --- | --- | --- |
| `jeu.hpp` | Décrire les données et les opérations du jeu | Pour savoir comment manipuler une partie |
| `jeu.cpp` | Déplacer le joueur, prendre une balise et recommencer | Pour changer une règle |
| `affichage.hpp` | Déclarer la fonction de dessin | Pour connaître les données nécessaires à l’affichage |
| `affichage.cpp` | Traduire les données en rectangles et en couleurs SDL | Pour changer l’apparence |
| `main.cpp` | Ouvrir la fenêtre, lire le clavier et enchaîner les images | Pour changer une commande ou le cycle de vie de la fenêtre |

## 3. Isoler les règles du jeu

### jeu.hpp · Décrire une partie

Un `Rectangle` contient quatre nombres. Le jeu peut donc calculer un contact sans fenêtre et sans carte graphique. `Jeu` regroupe les données qui doivent subsister d’une image à la suivante. L’indice `prochaine` désigne la balise à atteindre.

```cpp
#pragma once
#include <array>
#include <cstddef>

inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;

struct Rectangle {
    float x, y, w, h;
};

struct Jeu {
    Rectangle joueur{368, 268, 64, 64};
    std::array<Rectangle, 3> balises{{
        {80, 80, 32, 32}, {680, 440, 32, 32}, {400, 120, 32, 32}
    }};
    std::size_t prochaine = 0;
};

void recommencer(Jeu& jeu);
void avancer(Jeu& jeu, float dx, float dy, float secondes);
bool victoire(const Jeu& jeu);
```

**Trois détails à lire dans cet en-tête.** `#pragma once` évite de relire le même en-tête plusieurs fois pendant la compilation d’un même `.cpp`. `Jeu&` permet à la fonction de modifier la partie de l’appelant. `const Jeu&` permet de la consulter sans la copier. Les dimensions `inline constexpr` sont des constantes partageables entre plusieurs fichiers en C++17.

### jeu.cpp · Faire évoluer une partie

Ce fichier inclut son propre en-tête en premier. Une faute de nom ou de type devient ainsi plus facile à repérer. La fonction `seRecouvrent` sert uniquement au calcul des prises : le bloc `namespace { ... }` la rend locale à cette unité de compilation.

```cpp
#include "jeu.hpp"
#include <algorithm>
#include <cmath>

namespace {
bool seRecouvrent(const Rectangle& a, const Rectangle& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
           a.y < b.y + b.h && a.y + a.h > b.y;
}
}

void recommencer(Jeu& jeu)
{
    jeu = Jeu{};
}

bool victoire(const Jeu& jeu)
{
    return jeu.prochaine == jeu.balises.size();
}

void avancer(Jeu& jeu, float dx, float dy, float secondes)
{
    constexpr float vitesse = 240.0f;
    Rectangle& joueur = jeu.joueur;
    const float longueur = std::sqrt(dx * dx + dy * dy);
    if (longueur > 0.0f) {
        joueur.x += dx / longueur * vitesse * secondes;
        joueur.y += dy / longueur * vitesse * secondes;
    }

    joueur.x = std::clamp(joueur.x, 0.0f, largeurFenetre - joueur.w);
    joueur.y = std::clamp(joueur.y, 0.0f, hauteurFenetre - joueur.h);
    if (!victoire(jeu) && seRecouvrent(joueur, jeu.balises[jeu.prochaine])) {
        ++jeu.prochaine;
    }
}
```

**À suivre au doigt.** Dans la dernière condition, C++ évalue la partie gauche de `&&` en premier. Après la troisième prise, `victoire(jeu)` vaut vrai. La lecture d’une quatrième balise est ainsi évitée.

## 4. Confier le dessin à SDL

### affichage.hpp · Déclarer le dessin

Le dessin reçoit un moteur de rendu déjà créé et consulte la partie. Son résultat booléen permet à l’appelant de détecter une erreur SDL.

```cpp
#pragma once
#include "jeu.hpp"
#include <SDL3/SDL_render.h>

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu);
```

### affichage.cpp · Composer une image

Le passage de `Rectangle` à `SDL_FRect` se fait ici. Si tu veux changer le bleu du fond, tu sais désormais quel fichier ouvrir, et les calculs de déplacement restent indépendants de la couleur choisie.

```cpp
#include "affichage.hpp"

namespace {
bool remplir(SDL_Renderer* rendu, const Rectangle& r,
             Uint8 rouge, Uint8 vert, Uint8 bleu)
{
    const SDL_FRect zone{r.x, r.y, r.w, r.h};
    return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
        && SDL_RenderFillRect(rendu, &zone);
}
}

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu)
{
    const bool gagne = victoire(jeu);
    if (!SDL_SetRenderDrawColor(rendu, 20, gagne ? 95 : 30,
                                gagne ? 58 : 48, 255) ||
        !SDL_RenderClear(rendu)) {
        return false;
    }
    if (!gagne && !remplir(rendu, jeu.balises[jeu.prochaine], 65, 220, 205)) {
        return false;
    }
    return remplir(rendu, jeu.joueur, 255, 180, 65) && SDL_RenderPresent(rendu);
}
```

## 5. Relier les fichiers dans main.cpp

Lis d’abord les deux lignes en tête du fichier. La première donne accès à `Jeu`, `avancer` et `recommencer`. La seconde donne accès à `dessiner`. Plus bas, toute une image se résume aux deux appels `avancer(...)` puis `dessiner(...)`. Le clavier fournit une direction, le jeu détermine la nouvelle position, et le dessin utilise cette position.

```cpp
#include "jeu.hpp"
#include "affichage.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>

int main(int, char**)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Les trois balises", largeurFenetre,
                                     hauteurFenetre, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Jeu jeu;
    Uint64 precedent = SDL_GetTicksNS();
    bool enCours = true;
    int codeSortie = 0;
    while (enCours) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
                e.key.scancode == SDL_SCANCODE_SPACE) {
                recommencer(jeu);
            }
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        const float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];

        avancer(jeu, dx, dy, dt);
        if (!dessiner(rendu, jeu)) {
            SDL_Log("Dessin : %s", SDL_GetError());
            codeSortie = 1;
            break;
        }
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return codeSortie;
}
```

**Qui possède quoi ?** `main` crée la fenêtre et le moteur de rendu. Il prête le moteur à `dessiner` pour une image, puis détruit les ressources à la sortie, dans l’ordre inverse de leur création. Dans ce projet, l’en-tête spécial `SDL_main.h` se trouve uniquement dans le fichier qui définit `main`.

### Vérifier le découpage

Sélectionne **Debug | x64**, puis **Générer → Régénérer la solution**. Ouvre **Affichage → Sortie → Génération** pour suivre la compilation. Lance avec **Ctrl+F5**. Vérifie le déplacement en diagonale, les limites de la fenêtre, les trois prises et la remise à zéro avec Espace, en cours de partie puis après la victoire.

| Symptôme | Où chercher |
| --- | --- |
| C1083 sur `jeu.hpp` | Vérifie le nom complet, le dossier sur le disque et le chemin d’inclusion. |
| LNK2019 sur `avancer` | Vérifie que `jeu.cpp` appartient au projet actif et que sa définition correspond exactement à la déclaration. Un paramètre `double` à la place d’un `float` change la signature. |
| LNK2005 sur une fonction | Cherche un `.cpp` inclus par erreur ou un corps de fonction ordinaire dupliqué entre plusieurs unités de compilation. |
| LNK2019 sur un nom commençant par `SDL_` | Vérifie la dépendance `SDL3.lib` et le dossier des bibliothèques pour la configuration x64 active. |
| Windows réclame `SDL3.dll` au lancement | Vérifie la copie de la DLL à côté du nouvel exécutable. |

## 6. Ateliers

### A · Une commande de sortie

Ajoute la fermeture par Échap. La croix doit continuer à fonctionner, y compris après une victoire. Avant de coder, indique quels fichiers ont besoin de changer. Vérifie que les ressources sont libérées dans les deux cas.

### B · Une quatrième balise

Ajoute une quatrième balise en bas à gauche. Après la troisième prise, la fenêtre doit garder son fond bleu et afficher la dernière cible. Vérifie la victoire après la quatrième prise et la remise à zéro par Espace. Note quels fichiers ont eu besoin d’une modification.

## Pour retrouver les références

- [En-têtes et compilation séparée en C++ · Microsoft Learn](https://learn.microsoft.com/fr-fr/cpp/cpp/header-files-cpp)
- [Diagnostiquer LNK2019 · Microsoft Learn](https://learn.microsoft.com/fr-fr/cpp/error-messages/tool-errors/linker-tools-error-lnk2019)
- [Le point d’entrée d’un programme SDL3 · SDL Wiki](https://wiki.libsdl.org/SDL3/README-main-functions)
- [Créer la fenêtre et le moteur de rendu · SDL Wiki](https://wiki.libsdl.org/SDL3/SDL_CreateWindowAndRenderer)
