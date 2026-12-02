#include "affichage.hpp"
#include <cmath>
#include <string>

namespace {
bool disque(SDL_Renderer* r, Point centre, int rayon) {
    const float x = static_cast<float>(centre.x);
    const float y = static_cast<float>(centre.y);
    for (int dy = -rayon; dy <= rayon; ++dy) {
        const float dx = std::sqrt(static_cast<float>(rayon * rayon - dy * dy));
        if (!SDL_RenderLine(r, x - dx, y + dy, x + dx, y + dy)) return false;
    }
    return true;
}
}

bool dessiner(SDL_Renderer* r, const Jeu& jeu) {
    const bool victoire = jeu.phase == Phase::Victoire;
    if (!SDL_SetRenderDrawColor(r, 18, victoire ? 80 : 30, 48, 255)
        || !SDL_RenderClear(r)) return false;
    const SDL_FRect zone{float(Jeu::zone.x), float(Jeu::zone.y),
                         float(Jeu::zone.largeur), float(Jeu::zone.hauteur)};
    if (!SDL_SetRenderDrawColor(r, 33, 54, 80, 255) || !SDL_RenderFillRect(r, &zone)
        || !SDL_SetRenderDrawColor(r, 105, 163, 230, 255) || !SDL_RenderRect(r, &zone)
        || !SDL_RenderDebugText(r, zone.x + 8, zone.y + 8, "ZONE JOUEUR")
        || !disque(r, jeu.joueur.centre, static_cast<int>(jeu.joueur.rayon))) return false;
    if (!victoire) {
        const Disque& cible = jeu.balises[jeu.prises];
        if (!SDL_SetRenderDrawColor(r, 65, 220, 205, 255)
            || !disque(r, cible.centre, static_cast<int>(cible.rayon))) return false;
    }

    const Point pos = jeu.palet.centre;
    if (!SDL_SetRenderDrawColor(r, 255, 180, 65, 255)) return false;
    const Point direction = jeu.directionFrappe();
    if (jeu.aPortee() &&
        !SDL_RenderLine(r, static_cast<float>(pos.x), static_cast<float>(pos.y),
                        static_cast<float>(pos.x + 65 * direction.x),
                        static_cast<float>(pos.y + 65 * direction.y))) return false;
    if (!disque(r, pos, static_cast<int>(jeu.palet.rayon))) return false;

    const std::string info = "Balises : " + std::to_string(jeu.prises)
                           + "/4    Mur droit : " + jeu.piste.nomMurDroit();
    const char* aide = victoire ? "Victoire ! Espace : nouvelle partie"
        : "Fleches : bouger  Espace : frapper  R : rappel  M : mur";
    if (!SDL_SetRenderDrawColor(r, 31, 44, 64, 255)
        || !SDL_RenderLine(r, 0, 600, 799, 600)
        || !SDL_SetRenderDrawColor(r, victoire ? 44 : 61, 82, 105, 255)
        || !SDL_RenderFillRect(r, &boutonRappel)) return false;
    return SDL_SetRenderDrawColor(r, 240, 240, 240, 255)
        && SDL_RenderDebugText(r, 16, 615, info.c_str())
        && SDL_RenderDebugText(r, 16, 638, aide)
        && SDL_RenderDebugText(r, boutonRappel.x + 24, boutonRappel.y + 14, "Rappeler le palet")
        && SDL_RenderPresent(r);
}
