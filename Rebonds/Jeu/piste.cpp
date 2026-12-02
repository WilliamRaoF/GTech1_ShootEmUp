#include "piste.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
constexpr double infini = std::numeric_limits<double>::infinity();

double tempsMur(double x, double v, double minimum, double maximum) {
    if (v == 0) return infini;
    const double contact = v > 0 ? maximum : minimum;
    return std::max(0.0, (contact - x) / v);
}

// Intersection du trajet du centre avec la cible agrandie du rayon du palet.
double tempsCible(const Palet& p, const Disque& cible) {
    const double dx = p.centre.x - cible.centre.x;
    const double dy = p.centre.y - cible.centre.y;
    const double rayon = p.rayon + cible.rayon;
    const double c = dx * dx + dy * dy - rayon * rayon;
    if (c <= 0) return 0;
    const double b = dx * p.vitesse.x + dy * p.vitesse.y;
    if (b >= 0) return infini;
    const double a = p.vitesse.x * p.vitesse.x + p.vitesse.y * p.vitesse.y;
    const double delta = b * b - a * c;
    if (delta < 0) return infini;
    return c / (-b + std::sqrt(delta));
}
}

Piste::Piste(double l, double h)
    : largeur(l), hauteur(h), droite(std::make_unique<Amortissant>()) {}

void Piste::changerMateriau() {
    choix = (choix + 1) % 3;
    switch (choix) {
    case 0: droite = std::make_unique<Amortissant>(); break;
    case 1: droite = std::make_unique<Absorbant>(); break;
    case 2: droite = std::make_unique<Elastique>(); break;
    }
}

Contact Piste::avancer(Palet& p, double duree, const Disque* cible) const {
    while (duree > 0) {
        const double tx = tempsMur(p.centre.x, p.vitesse.x, p.rayon, largeur - p.rayon);
        const double ty = tempsMur(p.centre.y, p.vitesse.y, p.rayon, hauteur - p.rayon);
        const double mur = std::min(tx, ty);
        const double prise = cible ? tempsCible(p, *cible) : infini;
        const double trajet = std::min({prise, mur, duree});
        p.centre.x += p.vitesse.x * trajet;
        p.centre.y += p.vitesse.y * trajet;
        duree -= trajet;
        if (trajet == prise) return Contact::Balise;
        if (trajet < mur) break;

        if (tx == mur) {
            const bool versDroite = p.vitesse.x > 0;
            p.centre.x = versDroite ? largeur - p.rayon : p.rayon;
            const Materiau& surface = versDroite ? *droite : static_cast<const Materiau&>(bord);
            const Reponse reponse = surface.choc(p.vitesse.x);
            if (reponse.arret) {
                p.vitesse = {0, 0};
                return Contact::Absorption;
            }
            p.vitesse.x = reponse.normale;
        }
        if (ty == mur) {
            p.centre.y = p.vitesse.y > 0 ? hauteur - p.rayon : p.rayon;
            p.vitesse.y = bord.choc(p.vitesse.y).normale;
        }
    }
    return Contact::Aucun;
}
