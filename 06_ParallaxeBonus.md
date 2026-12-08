# Créer un runner pseudo-3D en C++ avec SDL 3.4

Objectif : reproduire la perspective d'un runner comme Subway Surfers avec le renderer 2D de SDL3 et SDL_image 3, sans moteur 3D ni OpenGL. Le joueur reste près du bas de l'écran, les rails convergent vers l'horizon et les obstacles grossissent en approchant.

## 1. Le principe de la projection

On représente chaque objet par trois coordonnées dans le monde : `x` (latéral), `y` (hauteur au-dessus du sol), `z` (distance devant la caméra). La caméra est située à une hauteur `cameraHeight` et regarde horizontalement vers l'avant.

```text
                  Horizon / point de fuite
                           *
                          /|\
                         / | \
                        /  |  \
                       /   |   \
                      /    |    \
                     /     |     \
                    /      |      \
                 gauche  centre  droite
```

La projection perspective est donnée par :

```cpp
float scale = focal / z;
float screenX = WIDTH / 2.0f + x * scale;
float screenY = horizon + (cameraHeight - y) * scale;
```

Plus `z` diminue, plus `scale` augmente. L'objet descend et grossit. On ne projette jamais un objet dont `z` est inférieur au plan proche (`NEAR_Z`), afin d'éviter une division par zéro ou des dimensions énormes.

Avec une focale de 420 et une hauteur de caméra de 2, un objet au sol à z=20 apparaît 42 pixels sous l'horizon ; à z=5, il apparaît 168 pixels sous l'horizon.

## 2. Préparer le projet

```text
Runner/
├── CMakeLists.txt
├── main.cpp
└── assets/
    ├── player.png    (facultatif)
    └── obstacle.png  (facultatif)
```

Utilise des PNG transparents, vus de dos pour le joueur et de face pour les obstacles. Le programme fonctionne aussi sans images grâce à des rectangles de remplacement.

`CMakeLists.txt` :

```cmake
cmake_minimum_required(VERSION 3.16)
project(Runner LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
add_executable(runner main.cpp)
target_link_libraries(runner PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)
```

Depuis le dossier du projet, avec SDL3 et SDL3_image installées :

```bash
cmake -S . -B build
cmake --build build
./build/runner
```

Sous Windows, lance l'exécutable généré (éventuellement dans `build/Debug`) depuis le dossier du projet. Les DLL SDL nécessaires doivent être accessibles. Si CMake ne trouve pas les bibliothèques, configure `CMAKE_PREFIX_PATH` vers leur installation.

## 3. Dessiner le sol et les rails

On projette les quatre sommets d'un rectangle du monde pour obtenir un trapèze à l'écran. `SDL_RenderGeometry` permet de dessiner ce quadrilatère avec deux triangles. Les rails sont des bandes étroites fixes dans le monde ; les traverses sont des bandes horizontales dont la profondeur diminue à chaque frame.

Pour le mouvement infini, on utilise `fmod` sur la distance parcourue : chaque traverse qui sort du champ est remplacée par une nouvelle au loin. Les bandes sont limitées au plan proche avant projection.

## 4. Déplacer les obstacles et le joueur

Chaque obstacle possède une voie (`-1`, `0`, `1`) et une profondeur `z`. À chaque frame :

```cpp
obstacle.z -= speed * dt;
```

Le joueur change de voie avec les flèches. Sa position latérale est interpolée pour éviter un déplacement instantané. Le joueur possède une profondeur fixe : on projette sa position avec la même formule que les obstacles.

Les sprites sont dessinés du plus éloigné au plus proche (algorithme du peintre), car le renderer 2D ne possède pas ici de tampon de profondeur.

## 5. Programme complet : main.cpp

```cpp
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cmath>
#include <vector>
#include <random>

constexpr int WIDTH = 480, HEIGHT = 800;
constexpr float HORIZON = 190.0f, FOCAL = 420.0f;
constexpr float CAMERA_H = 2.0f;
constexpr float NEAR_Z = 1.0f, FAR_Z = 100.0f;
constexpr float LANE_W = 1.6f, PLAYER_Z = 2.0f;
constexpr float ROAD_HALF = 2.65f;

struct Point { float x, y; };
struct Obstacle { int lane; float z; };

Point project(float x, float y, float z) {
    float s = FOCAL / z;
    return {WIDTH * 0.5f + x * s,
            HORIZON + (CAMERA_H - y) * s};
}

// Rectangle au sol, converti en deux triangles.
void groundQuad(SDL_Renderer* r, float left, float right,
                float nearZ, float farZ, SDL_FColor color) {
    nearZ = std::max(nearZ, NEAR_Z);
    farZ = std::min(farZ, FAR_Z);
    if (nearZ >= farZ) return;
    Point p[] = {project(left, 0, nearZ),
                 project(right, 0, nearZ),
                 project(right, 0, farZ),
                 project(left, 0, farZ)};
    SDL_Vertex v[4]{};
    for (int i = 0; i < 4; ++i) {
        v[i].position = {p[i].x, p[i].y};
        v[i].color = color;
    }
    int indices[] = {0, 1, 2, 0, 2, 3};
    SDL_RenderGeometry(r, nullptr, v, 4, indices, 6);
}

void drawTrack(SDL_Renderer* r, float distance) {
    groundQuad(r, -ROAD_HALF, ROAD_HALF, NEAR_Z, FAR_Z,
               {0.24f, 0.25f, 0.28f, 1});
    constexpr float spacing = 1.2f;
    float phase = std::fmod(distance, spacing);
    for (float z = FAR_Z - phase; z > NEAR_Z - 0.2f;
         z -= spacing) {
        groundQuad(r, -ROAD_HALF, ROAD_HALF, z, z + 0.2f,
                   {0.48f, 0.32f, 0.20f, 1});
    }
    for (int lane = -1; lane <= 1; ++lane) {
        for (float side : {-0.48f, 0.48f}) {
            float x = lane * LANE_W + side;
            groundQuad(r, x - 0.045f, x + 0.045f,
                       NEAR_Z, FAR_Z, {0.78f, 0.80f, 0.83f, 1});
        }
    }
}

// Sprite vertical ancré par ses pieds au sol.
void drawSprite(SDL_Renderer* r, SDL_Texture* texture,
                float x, float z, float w, float h,
                Uint8 red, Uint8 green, Uint8 blue) {
    if (z < NEAR_Z || z > FAR_Z) return;
    Point foot = project(x, 0, z);
    float s = FOCAL / z;
    SDL_FRect dst{foot.x - w*s/2, foot.y - h*s, w*s, h*s};
    if (texture) {
        SDL_RenderTexture(r, texture, nullptr, &dst);
    } else {
        SDL_SetRenderDrawColor(r, red, green, blue, 255);
        SDL_RenderFillRect(r, &dst);
    }
}

int main(int argc, char** argv) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        return 1;
    }
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer("Runner pseudo-3D",
            WIDTH, HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Fenetre: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1);
    SDL_Texture* player = IMG_LoadTexture(renderer, "assets/player.png");
    SDL_Texture* obstacle = IMG_LoadTexture(renderer, "assets/obstacle.png");
    if (player) SDL_SetTextureBlendMode(player, SDL_BLENDMODE_BLEND);
    if (obstacle) SDL_SetTextureBlendMode(obstacle, SDL_BLENDMODE_BLEND);

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> randomLane(-1, 1);
    std::vector<Obstacle> obstacles;
    int lane = 0;
    float playerX = 0, distance = 0, speed = 10;
    float spawnTimer = 0;
    bool running = true, gameOver = false;
    Uint64 last = SDL_GetTicksNS();

    while (running) {
        Uint64 now = SDL_GetTicksNS();
        float dt = std::min(float((now-last)/1e9), 0.05f);
        last = now;
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                if (e.key.key == SDLK_ESCAPE) running = false;
                if (!gameOver && e.key.key == SDLK_LEFT)
                    lane = std::max(-1, lane-1);
                if (!gameOver && e.key.key == SDLK_RIGHT)
                    lane = std::min(1, lane+1);
                if (gameOver && e.key.key == SDLK_R) {
                    obstacles.clear();
                    lane = 0; playerX = 0; distance = 0;
                    speed = 10; spawnTimer = 0; gameOver = false;
                    SDL_SetWindowTitle(window, "Runner pseudo-3D");
                }
            }
        }
        if (!running) break;
        if (!gameOver) {
            playerX += (lane*LANE_W-playerX)*(1-std::exp(-12*dt));
            speed = std::min(24.0f, speed + 0.35f*dt);
            distance += speed*dt;
            spawnTimer -= dt;
            if (spawnTimer <= 0) {
                obstacles.push_back({randomLane(rng), 45.0f});
                spawnTimer = 1.3f;
            }
            for (auto& o : obstacles) {
                float oldZ = o.z;
                o.z -= speed*dt;
                // Test continu sur z pour ne pas sauter la zone de collision.
                if (oldZ >= PLAYER_Z-0.45f && o.z <= PLAYER_Z+0.45f
                    && std::abs(o.lane*LANE_W-playerX) < 0.65f) {
                    gameOver = true;
                    SDL_SetWindowTitle(window, "Perdu ! R pour recommencer");
                }
            }
            obstacles.erase(std::remove_if(obstacles.begin(), obstacles.end(),
                [](const Obstacle& o){ return o.z < NEAR_Z; }), obstacles.end());
        }

        SDL_SetRenderDrawColor(renderer, 120, 185, 225, 255);
        SDL_RenderClear(renderer);
        SDL_FRect ground{0, HORIZON, float(WIDTH), HEIGHT-HORIZON};
        SDL_SetRenderDrawColor(renderer, 76, 110, 75, 255);
        SDL_RenderFillRect(renderer, &ground);
        drawTrack(renderer, distance);

        std::sort(obstacles.begin(), obstacles.end(),
                  [](const Obstacle& a, const Obstacle& b){ return a.z > b.z; });
        for (const auto& o : obstacles)
            if (o.z >= PLAYER_Z)
                drawSprite(renderer, obstacle, o.lane*LANE_W, o.z,
                           0.8f, 1.0f, 230, 150, 40);
        drawSprite(renderer, player, playerX, PLAYER_Z,
                   0.5f, 0.85f, 220, 65, 65);
        for (const auto& o : obstacles)
            if (o.z < PLAYER_Z)
                drawSprite(renderer, obstacle, o.lane*LANE_W, o.z,
                           0.8f, 1.0f, 230, 150, 40);
        SDL_RenderPresent(renderer);
        SDL_Delay(1);
    }
    if (player) SDL_DestroyTexture(player);
    if (obstacle) SDL_DestroyTexture(obstacle);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
```

## 6. Comprendre les réglages

| Constante | Effet |
|---|---|
| `FOCAL` | Plus grande : zoom plus fort |
| `HORIZON` | Position verticale du point de fuite |
| `CAMERA_H` | Hauteur de la caméra |
| `LANE_W` | Écart entre les voies |
| `PLAYER_Z` | Distance du joueur à la caméra |
| `speed` | Vitesse en unités du monde par seconde |

Les dimensions des sprites sont exprimées en unités du monde, pas en pixels. Les collisions sont calculées dans le monde, indépendamment de la taille affichée. Les flèches gauche/droite changent de voie ; R relance après une collision ; Échap quitte.

## 7. Ajouter du parallaxe et des bâtiments

Dessine un ciel fixe avant le sol. Pour les bâtiments, crée des objets à `x = ±4`, avec une profondeur `z` qui diminue comme celle des obstacles. Projette-les avec `drawSprite`, puis recycle-les au loin lorsqu'ils franchissent le plan proche. Trie tous les sprites (bâtiments, obstacles et joueur) ensemble par profondeur pour conserver les bonnes superpositions.

Les objets du monde doivent partager la même vitesse longitudinale : la perspective produit naturellement un déplacement apparent plus rapide au premier plan. Réserve les coefficients de parallaxe différents aux couches décoratives lointaines (montagnes, nuages, skyline).

## 8. Aller plus loin

- Saut : ajouter une hauteur `playerY`, une vitesse verticale et la gravité ; projeter les pieds à cette hauteur et adapter les collisions.
- Pièces : réutiliser la structure des obstacles avec un type différent.
- Trains : dessiner plusieurs faces projetées avec `SDL_RenderGeometry` plutôt qu'un simple sprite.
- Score : utiliser la distance parcourue, puis afficher du texte avec SDL_ttf 3.
- Décor texturé : attribuer des coordonnées UV aux sommets des quadrilatères. Pour limiter les déformations, subdiviser le sol en petites bandes de profondeur.

## Limites de cette version

Ce prototype utilise une caméra fixe, des sprites verticaux et une projection perspective manuelle ; ce n'est pas un moteur 3D complet. Les obstacles sont de simples panneaux 2D et les collisions utilisent des seuils approximatifs. Les dimensions, la vitesse et les commandes sont des choix de départ modifiables. Le code cible SDL 3.4 et SDL_image 3, mais n'a pas été compilé ni exécuté dans un environnement SDL ici. Les textures ne sont pas fournies ; elles sont facultatives.
