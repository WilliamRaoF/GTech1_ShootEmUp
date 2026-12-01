# Corrigés · Découvrir SDL 3.4 en C++

Chaque section correspond au chapitre de même numéro dans le cours. Les extraits de code se placent dans le programme de départ de ce chapitre.

## 1. Du code source à la fenêtre de console

L’exécutable et la DLL x64 se trouvent côte à côte. Le nom volontairement erroné provoque une erreur de l’éditeur de liens, généralement LNK1104. Une erreur sur l’inclusion conduit au dossier contenant `SDL3/SDL.h`. Une DLL manquante au lancement conduit au dossier de l’exécutable actif, différent pour Debug et Release.

## 2. Un interrupteur pour la lumière

**Essai de couleur.** Augmenter uniquement la composante rouge fait passer le fond du bleu nuit au rouge sombre.

**Indices.** Un booléen suffit pour mémoriser le mode. SDL distingue la première pression et les répétitions envoyées par le clavier. Le changement de mode appartient à la boucle des événements. Le choix de la couleur appartient au dessin de chaque image.

**Corrigé à intégrer.** Avant `while (enCours)`, déclare `bool clair = false;`. Dans `while (SDL_PollEvent(&evenement))`, juste après le test de fermeture, ajoute le bloc suivant.

```cpp
if (evenement.type == SDL_EVENT_KEY_DOWN &&
    evenement.key.scancode == SDL_SCANCODE_SPACE &&
    !evenement.key.repeat) {
    clair = !clair;
}
```

Remplace la ligne qui choisit la couleur du fond par ces lignes, en gardant l’effacement et la présentation juste après.

```cpp
if (clair) {
    SDL_SetRenderDrawColor(rendu, 225, 230, 240, 255);
} else {
    SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
}
```

**Au débogueur.** La première pression fait passer le booléen de faux à vrai. Une deuxième pression le ramène à faux. Si tu le réinitialises au début de chaque image, la couleur choisie ne persiste pas.

## 3. Construire un drapeau

**Essai de rectangle.** Avec les valeurs proposées, le rectangle apparaît dans le coin supérieur gauche. Il mesure 120 pixels de large et 40 de haut.

**Préparer les bandes.** Ajoute `#include <vector>`, `#include <array>` et `#include <cstddef>` en haut du fichier. Dans le programme du chapitre 3, remplace la déclaration du carré par ce bloc, avant `while (enCours)`.

```cpp
constexpr float largeurDrapeau = 300.0f;
constexpr float hauteurDrapeau = 180.0f;
constexpr std::array<SDL_Color, 3> couleurs{{
    {30, 70, 170, 255},    // bleu
    {245, 245, 245, 255},  // blanc
    {210, 45, 55, 255}     // rouge
}};

const float largeurBande = largeurDrapeau / couleurs.size();
const float xDepart = (largeur - largeurDrapeau) / 2.0f;
const float y = (hauteur - hauteurDrapeau) / 2.0f;

std::vector<SDL_FRect> bandes;
for (std::size_t i = 0; i < couleurs.size(); ++i) {
    const float x = xDepart + static_cast<float>(i) * largeurBande;
    bandes.push_back({x, y, largeurBande, hauteurDrapeau});
}
```

Chaque appel à `push_back` ajoute un rectangle à la fin du vecteur. Les positions sont calculées une seule fois. L’indice 0 associe la bande de gauche au bleu, l’indice 1 celle du milieu au blanc et l’indice 2 celle de droite au rouge.

**Afficher le drapeau.** Dans la boucle principale, remplace les deux lignes qui dessinaient le carré par cette boucle, entre `SDL_RenderClear(rendu)` et `SDL_RenderPresent(rendu)`.

```cpp
for (std::size_t i = 0; i < bandes.size(); ++i) {
    const SDL_Color& couleur = couleurs[i];
    SDL_SetRenderDrawColor(rendu, couleur.r, couleur.g, couleur.b, couleur.a);
    SDL_RenderFillRect(rendu, &bandes[i]);
}
```

**Vérification.** Pour une largeur de 300 pixels, les bandes commencent à 250, 350 et 450. Pour 360 pixels, elles commencent à 220, 340 et 460. Dans les deux cas, leur ordonnée est 210. Le carré noir est visible quand il est dessiné après les bandes. Dans l’autre ordre, les bandes le recouvrent.

## 4. Mesurer un déplacement

**Petit défi.** Place le carré à 20 pixels du coin supérieur gauche et double sa vitesse. Tu peux vérifier ta solution en modifiant uniquement les deux premières valeurs de `carre` et la constante `vitesse` : elles deviennent `20.0f`, `20.0f` et `480.0f`.

| Touches | Direction avant normalisation | Déplacement attendu en 25 ms |
| --- | --- | --- |
| → | (1, 0) | 6 pixels vers la droite |
| ↑ + → | (1, −1) | Environ 4,24 pixels vers la droite et 4,24 vers le haut, soit 6 au total |
| ← + → | (0, 0) | 0 pixel |

### La course des 480 pixels

**Interprétation.** Le trajet théorique dure (500 − 20) / 240 = **2 secondes**. Avec le temps mesuré, les deux délais donnent des durées voisines tant que les images restent sous le plafond de 50 ms. L’affichage à 32 ms avance par pas plus visibles. Avec un temps fixé artificiellement à 16 ms, chaque image fait avancer le carré de 3,84 pixels quelle que soit sa durée réelle. Espacer davantage les images ralentit alors le trajet. Rétablis `dt` et le délai de 16 ms.

### Sprint

**Défi.** Ajoute un sprint pendant que Maj gauche est maintenue. Le carré doit retrouver sa vitesse habituelle au relâchement et rester dans la fenêtre. Après la lecture de `touches`, calcule `const float vitesseActive = touches[SDL_SCANCODE_LSHIFT] ? 2.0f * vitesse : vitesse;`. Utilise `vitesseActive` dans les deux lignes de déplacement. Reprends le trajet chronométré en maintenant Maj : tu devrais approcher une seconde.

## 5. Les trois balises

Sur l’axe horizontal, le bord gauche du joueur doit être avant le bord droit de la cible, et son bord droit après le bord gauche de la cible. Applique le même raisonnement en hauteur. Les quatre conditions doivent être vraies sur la même image. Pour ce jeu, deux bords qui se touchent exactement comptent comme un contact de surface nulle : il faut avancer un peu plus pour prendre la balise.

**Cas sur papier.** À (80, 105), les bords se touchent. À (81, 105), le joueur entre d’un pixel dans la cible. À (81, 79), le joueur passe au-dessus de la cible.

### Corrigé à intégrer dans le programme du chapitre 4

**1. Avant `main`**, ajoute cette fonction. Les références constantes permettent de consulter les deux rectangles sans les copier ni modifier leur position.

```cpp
bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b)
{
    return a.x < b.x + b.w && a.x + a.w > b.x &&
           a.y < b.y + b.h && a.y + a.h > b.y;
}
```

**2. Au début de `main`**, remplace la déclaration de `carre` par les lignes suivantes. Ajoute aussi `#include <array>` en haut du fichier. L’indice 0 désigne la première balise. Quand l’indice atteint la taille du tableau, la partie est gagnée.

```cpp
const SDL_FRect depart{368.0f, 268.0f, 64.0f, 64.0f};
SDL_FRect carre = depart;
const std::array<SDL_FRect, 3> balises{{
    {80.0f, 80.0f, 32.0f, 32.0f},
    {680.0f, 440.0f, 32.0f, 32.0f},
    {400.0f, 120.0f, 32.0f, 32.0f}
}};
std::size_t indice = 0;
```

**3. Dans la boucle des événements**, après le test de fermeture, ajoute la remise à zéro. Vérifie que maintenir Espace ne recommence pas la partie à chaque répétition de touche.

```cpp
if (evenement.type == SDL_EVENT_KEY_DOWN &&
    evenement.key.scancode == SDL_SCANCODE_SPACE &&
    !evenement.key.repeat) {
    carre = depart;
    indice = 0;
}
```

**4. Après les deux limites `std::clamp`**, remplace le bloc de dessin, depuis la couleur du fond jusqu’à `SDL_RenderPresent` inclus, par le suivant. Garde le délai juste après. L’ordre du test est important : C++ vérifie d’abord que l’indice est valide avant de consulter le tableau. L’accès à la balise lors du dessin a sa propre condition, car l’indice peut avoir changé entre-temps.

```cpp
if (indice < balises.size() && seRecouvrent(carre, balises[indice])) {
    ++indice;
}

const bool victoire = (indice == balises.size());
if (victoire) {
    SDL_SetRenderDrawColor(rendu, 20, 95, 58, 255);
} else {
    SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
}
SDL_RenderClear(rendu);

if (!victoire) {
    SDL_SetRenderDrawColor(rendu, 65, 220, 205, 255);
    SDL_RenderFillRect(rendu, &balises[indice]);
}
SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255);
SDL_RenderFillRect(rendu, &carre);
SDL_RenderPresent(rendu);
```
