#pragma once
#include "materiau.hpp"
#include <memory>

struct Point { double x, y; };
struct Disque { Point centre; double rayon; };
struct Palet {
    Point centre{400, 300};
    Point vitesse{0, 0};
    double rayon = 10;
};
enum class Contact { Aucun, Balise, Absorption };

class Piste {
public:
    explicit Piste(double largeur = 800, double hauteur = 600);
    void changerMateriau();
    const char* nomMurDroit() const { return droite->nom(); }
    Contact avancer(Palet& p, double duree, const Disque* cible = nullptr) const;
private:
    double largeur, hauteur;
    Elastique bord;
    unsigned choix = 0;
    std::unique_ptr<Materiau> droite;
};
