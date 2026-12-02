# SDL_image · Habiller Les quatre balises

Ton palet orange est dessiné ligne par ligne. Tu vas lui donner l’apparence d’un palet de hockey en chargeant un PNG transparent. Au premier coup, vérifie un détail : la ligne de frappe doit toujours partir du centre du palet. C’est le fil conducteur de ce cours : faire coïncider une image avec un objet du jeu.

**Point de départ.** Ouvre le projet *Les quatre balises* dans Visual Studio 2026, en C++17 et x64. L’archive de l’atelier contient deux images prêtes à utiliser : **palet.png** et **balises.png**. Le second fichier est une planche de quatre motifs alignés horizontalement.

## 1. Du fichier PNG à l’image à l’écran

| Élément | Où vit-il ? | À quoi sert-il ? |
| --- | --- | --- |
| PNG | Sur le disque | Conserver les couleurs et la transparence de l’image. |
| Texture | Dans les ressources du moteur de rendu | Réutiliser l’image pendant toute la partie. |
| Rectangle source | Dans la texture, en pixels de l’image | Choisir le motif à lire. |
| Rectangle de destination | Dans le repère du rendu | Placer et dimensionner le motif sur la piste. |

**SDL_image** décode le PNG. **SDL** dessine la texture à chaque image. Un PNG de 64 × 64 peut donc représenter un palet de 20 × 20 sur la piste. Les pixels transparents laissent voir le terrain. Le rayon utilisé pour les rebonds et les prises reste défini par le jeu.

## 2. Ajouter SDL3_image au projet Jeu

1. Sur la page officielle des versions, choisis une version stable de **SDL3_image 3.x** compatible avec ta version de SDL 3.4, puis le paquet de développement **VC** pour Visual C++. Extrais-le de sorte que le fichier **C:\Dev\SDL3_image\include\SDL3_image\SDL_image.h** existe. [Versions officielles de SDL_image](https://github.com/libsdl-org/SDL_image/releases)
2. Dans les propriétés du **projet Jeu**, sélectionne **Toutes les configurations** et **x64**. Ajoute les valeurs ci-dessous aux réglages déjà présents pour SDL. Conserve les valeurs héritées.

| Propriété | Valeur à ajouter |
| --- | --- |
| C/C++ → Général → Autres répertoires Include | `C:\Dev\SDL3_image\include` |
| Éditeur de liens → Général → Répertoires de bibliothèques supplémentaires | `C:\Dev\SDL3_image\lib\x64` |
| Éditeur de liens → Entrée → Dépendances supplémentaires | `SDL3_image.lib` |

3. Copie le dossier **assets** de l’atelier à côté de **Jeu.vcxproj**. Dans **Événements de build → Événement post-build**, garde la copie de SDL3.dll et ajoute les deux lignes suivantes. Adapte le chemin si tu as extrait la bibliothèque ailleurs.

```bat
copy /Y "C:\Dev\SDL3_image\lib\x64\SDL3_image.dll" "$(TargetDir)SDL3_image.dll"
xcopy /E /I /Y "$(ProjectDir)assets" "$(TargetDir)assets\"
```

4. **Régénère le projet Jeu.** Ouvre le dossier de Jeu.exe et vérifie que tu y trouves SDL3.dll, SDL3_image.dll et le sous-dossier assets avec les deux PNG. Régénère aussi après avoir remplacé uniquement un PNG : une compilation incrémentale peut ignorer l’étape post-build lorsque le C++ est à jour.

## 3. Charger le palet une seule fois

Dans **main.cpp**, ajoute les en-têtes **SDL3_image/SDL_image.h** et **string**. Colle cette fonction avant le point d’entrée. Sous Windows, elle construit le chemin à partir du dossier de l’exécutable. Tu peux ainsi lancer le jeu depuis Visual Studio ou depuis l’Explorateur.

```cpp
SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + nom;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}
```

Dans **main**, juste après la création réussie de la fenêtre et du renderer et avant la boucle de jeu, ajoute :

```cpp
SDL_Texture* imagePalet = chargerImage(rendu, "palet.png");
if (!imagePalet) {
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 1;
}
```

À la sortie de la boucle, ajoute **SDL_DestroyTexture(imagePalet);** juste avant la destruction du renderer. Le palet peut être rappelé cent fois : sa texture reste chargée. La ressource appartient ici à la partie graphique du programme ; le moteur de physique ne manipule que le centre et le rayon du palet.

## 4. Dessiner le PNG au bon endroit

Dans **affichage.hpp** et **affichage.cpp**, ajoute le paramètre **SDL_Texture* imagePalet** après le paramètre du jeu dans la déclaration et la définition de **dessiner**. Dans **main.cpp**, passe **imagePalet** en troisième argument de l’appel à **dessiner**.

Dans **affichage.cpp**, repère le dessin du palet, juste après la ligne de frappe. Remplace uniquement l’appel qui dessinait son disque par ce bloc :

```cpp
const float rayon = static_cast<float>(jeu.palet.rayon);
const SDL_FRect destination{
    static_cast<float>(pos.x) - rayon,
    static_cast<float>(pos.y) - rayon,
    2.0f * rayon,
    2.0f * rayon
};
if (!SDL_RenderTexture(r, imagePalet, nullptr, &destination)) return false;
```

Le troisième argument, **nullptr**, sélectionne le PNG entier. Pour le palet rappelé au point (150, 300), avec un rayon de 10, la destination commence en (140, 290) et mesure 20 × 20. Si tu plaçais directement le coin de l’image en (150, 300), le dessin serait décalé de dix pixels sur chaque axe, même si les collisions restaient justes.

**À l’écran.** Le palet porte maintenant un anneau orange et un reflet. Approche le joueur, frappe, puis clique sur « Rappeler le palet ». Observe la position du reflet après le rappel et le terrain visible autour du disque. Tu peux remplacer le PNG par un autre dessin carré pour comparer les rendus.

## 5. Lire une planche de sprites

Une *planche de sprites* regroupe plusieurs images dans une texture. La planche fournie mesure **128 × 32 pixels**. Chaque case carrée fait 32 pixels de côté. Le premier motif commence au bord gauche ; pour passer au motif suivant, décale la fenêtre de lecture d’une largeur de case. Tous les motifs ont le même centre dans leur case.

![Planche des quatre balises](illustrations/balises.png)

La découpe de la planche utilise le rectangle **source**. La taille et la position de la balise active dans l’arène utilisent le rectangle **destination**. Tu peux vérifier les deux indépendamment : un mauvais symbole signale souvent une erreur de découpe ; un bon symbole mal placé signale plutôt une erreur de destination.

## Ateliers

**A · Quatre balises, quatre motifs.** Charge la planche une fois, puis affiche son premier motif sur la première cible. À chaque prise, affiche le motif suivant à la nouvelle position. Réutilise le compteur de prises du projet. Après la victoire, aucune cible ne doit être dessinée. Prévois le nettoyage si le palet se charge correctement et que la planche est introuvable.

**B · Tester la séparation entre dessin et physique.** Agrandis temporairement le dessin du palet de 20 à 40 pixels de diamètre. Avant de tirer, prédis où le contact avec la cible se produira. Vérifie que le centre reste aligné avec la ligne de frappe, puis rétablis la taille de départ.

**C · Diagnostiquer une image absente.** Dans le dossier de sortie, renomme temporairement palet.png et lance directement Jeu.exe. Relève le chemin affiché dans la console. Rétablis le fichier, puis explique comment tu distingues ce problème d’une DLL manquante ou d’une erreur de liaison.

**Documentation officielle.** [Charger une texture](https://wiki.libsdl.org/SDL3_image/IMG_LoadTexture) · [Dossier de l’application](https://wiki.libsdl.org/SDL3/SDL_GetBasePath) · [Dessiner une texture](https://wiki.libsdl.org/SDL3/SDL_RenderTexture)
