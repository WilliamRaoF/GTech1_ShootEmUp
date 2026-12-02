#include "jeu.hpp"
#include <algorithm>
#include <cmath>

bool Jeu::aPortee() const {
    return phase != Phase::Victoire &&
        std::hypot(palet.centre.x - joueur.centre.x, palet.centre.y - joueur.centre.y)
        <= joueur.rayon + palet.rayon + 8;
}

Point Jeu::directionFrappe() const {
    const double dx = palet.centre.x - joueur.centre.x;
    const double dy = palet.centre.y - joueur.centre.y;
    const double distance = std::hypot(dx, dy);
    if (distance < 1e-8) return orientation;
    return {dx / distance, dy / distance};
}

void Jeu::rappeler() {
    if (phase == Phase::Victoire) return;
    palet.centre = remise;
    palet.vitesse = {0, 0};
    phase = Phase::Pret;
}

void Jeu::espace() {
    if (phase == Phase::Victoire) {
        *this = Jeu{};
    } else if (aPortee()) {
        const Point direction = directionFrappe();
        palet.vitesse = {360 * direction.x, 360 * direction.y};
        phase = Phase::EnVol;
    }
}

void Jeu::avancer(double secondes, int dx, int dy) {
    if (phase == Phase::Victoire) return;
    const double norme = std::hypot(dx, dy);
    if (norme > 0) {
        orientation = {dx / norme, dy / norme};
        joueur.centre.x = std::clamp(joueur.centre.x + orientation.x * 190 * secondes,
                                     zone.x + joueur.rayon, zone.x + zone.largeur - joueur.rayon);
        joueur.centre.y = std::clamp(joueur.centre.y + orientation.y * 190 * secondes,
                                     zone.y + joueur.rayon, zone.y + zone.hauteur - joueur.rayon);
    }

    if (phase != Phase::EnVol) return;
    const Contact contact = piste.avancer(palet, secondes, &balises[prises]);
    if (contact == Contact::Balise) {
        ++prises;
        if (prises == balises.size()) {
            palet.vitesse = {0, 0};
            phase = Phase::Victoire;
            return;
        }
        rappeler();
    } else if (contact == Contact::Absorption) {
        rappeler();
    }
}
