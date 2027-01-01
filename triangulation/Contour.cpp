//
// Created by 33678 on 29/12/2026.
//

#include "Contour.h"

/** verifie si p est sur le segment [a,b] */
static bool estSurSegment(const Vecteur2D & p, const Vecteur2D & a, const Vecteur2D & b)
{
    return Vecteur2D::det(b - a, p - a) == 0 && (a - p) * (b - p) <= 0;
}

/**
 * On tire une demi-droite horizontale depuis p et on compte les cotes qu'elle traverse :
 * p est a l'interieur si ce nombre est impair
 * */
bool estDansContour(const Vecteur2D & p, const vector<Vecteur2D> & contour)
{
    bool dedans = false;

    for (size_t i = 0; i < contour.size(); i++)
    {
        const Vecteur2D & a = contour[i];
        const Vecteur2D & b = contour[(i + 1) % contour.size()];

        if (estSurSegment(p, a, b)) return true;

        const bool traverse = (a.y > p.y) != (b.y > p.y);
        if (traverse && p.x < a.x + (p.y - a.y) * (b.x - a.x) / (b.y - a.y)) dedans = !dedans;
    }
    return dedans;
}
