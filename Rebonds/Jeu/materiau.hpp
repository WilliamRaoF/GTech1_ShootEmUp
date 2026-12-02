#pragma once
#include <cmath>

struct Reponse {
    double normale;
    bool arret;
};

class Materiau {
public:
    virtual ~Materiau() = default;
    virtual Reponse choc(double vitesseNormale) const = 0;
    virtual const char* nom() const = 0;
};

class Elastique final : public Materiau {
public:
    Reponse choc(double v) const override { return {-v, false}; }
    const char* nom() const override { return "elastique"; }
};

class Amortissant final : public Materiau {
public:
    Reponse choc(double v) const override { return {-0.75 * v, false}; }
    const char* nom() const override { return "amortissant"; }
};

class Absorbant final : public Materiau {
public:
    Reponse choc(double v) const override {
        if (std::abs(v) <= 100.0) return {0.0, true};
        return {-0.5 * v, false};
    }
    const char* nom() const override { return "absorbant"; }
};
