#pragma once
#include "piste.hpp"
#include <array>
#include <cstddef>

enum class Phase { Pret, EnVol, Victoire };

struct Zone {
    double x, y, largeur, hauteur;
};

struct Jeu {
    static constexpr Zone zone{20, 140, 220, 320};
    static constexpr Point remise{150, 300};
    Disque joueur{{102, 300}, 15};
    Point orientation{1, 0};
    Piste piste{};
    Palet palet{remise, {0, 0}, 10};
    std::array<Disque, 4> balises{{
        {{530,300},16}, {{700,110},16}, {{680,490},16}, {{420,180},16}
    }};
    std::size_t prises = 0;
    Phase phase = Phase::Pret;
    bool aPortee() const;
    Point directionFrappe() const;
    void espace();
    void rappeler();
    void avancer(double secondes, int dx, int dy);
};
