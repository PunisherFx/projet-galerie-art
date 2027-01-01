//
// Created by 33678 on 29/12/2026.
//

#include "Contour.h"

bool estDansContour(Vecteur2D & p, Vecteur2D* contour, int nbContour) {
    bool appartient = false;

    for (int i = 0, j = nbContour - 1; i < nbContour;j = i++) {
        double xi = contour[i].x;
        double yi = contour[i].y;
        double xj = contour[j].x;
        double yj = contour[j].y;


        double det = (p.x - xj) * (yi - yj) - (p.y - yj) * (xi - xj);

        if (det == 0.0 && p.x >= (xi < xj ? xi : xj) &&
            p.y >= (yi < yj ? yi : yj) &&
            p.x <= (xi > xj ? xi : xj) &&
            p.y <= (yi > yj ? yi : yj)) {
            return true;
            }

        if ((yi > p.y) != (yj > p.y)) {

            double intersectionX = xi + (p.y - yi) * (xj - xi) / (yj - yi);

            if (p.x < intersectionX) {
                appartient = !appartient;
            }
        }
    }
    return appartient;
}