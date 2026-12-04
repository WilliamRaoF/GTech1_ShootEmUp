#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <cmath>
#include <string>

constexpr int largeur = 800;
constexpr int hauteur = 450;

struct Calque {
    const char* fichier;
    double facteur;
    SDL_Texture* texture = nullptr;
};

bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX) {
    double decalage = std::fmod(cameraX * plan.facteur, largeur);
    if (decalage < 0) decalage += largeur;
    SDL_FRect destination{static_cast<float>(-decalage), 0, largeur, hauteur};
    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
    destination.x += largeur;
    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}

int jouer(SDL_Renderer* rendu) {
    std::array<Calque, 4> plans{{
        {"ciel.png", 0.10}, {"montagnes.png", 0.30},
        {"foret.png", 0.60}, {"premier-plan.png", 1.00}
    }};
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return 1;
    }
    for (auto& plan : plans) {
        const std::string chemin = std::string(base) + "assets/" + plan.fichier;
        plan.texture = IMG_LoadTexture(rendu, chemin.c_str());
        if (!plan.texture) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            return 1;
        }
    }

    double cameraX = 0;
    Uint64 precedent = SDL_GetTicksNS();
    for (;;) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT ||
                (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
                return 0;
        }
        const Uint64 maintenant = SDL_GetTicksNS();
        const double secondes = static_cast<double>(maintenant - precedent) / 1.0e9;
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const int direction = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        cameraX += direction * 200.0 * secondes;

        if (!SDL_RenderClear(rendu)) break;
        bool dessinOK = true;
        for (const auto& plan : plans) {
            if (!dessinerCalque(rendu, plan, cameraX)) {
                dessinOK = false;
                break;
            }
        }
        if (!dessinOK || !SDL_RenderPresent(rendu)) break;
        SDL_Delay(8);
    }
    SDL_Log("Dessin : %s", SDL_GetError());
    return 1;
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Parallaxe - fleches gauche / droite",
                                     largeur, hauteur, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    const int resultat = jouer(rendu);
    SDL_DestroyRenderer(rendu); // Libère aussi toutes les textures associées.
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return resultat;
}
