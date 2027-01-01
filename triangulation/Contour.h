//
// Created by 33678 on 29/12/2026.
//

#ifndef GALERIE_CONTOUR_H
#define GALERIE_CONTOUR_H

#include <vector>
#include <Vecteur2D.h>

/** verifie si p est a l'interieur du contour, ou sur son bord */
bool estDansContour(const Vecteur2D & p, const vector<Vecteur2D> & contour);

#endif //GALERIE_CONTOUR_H
