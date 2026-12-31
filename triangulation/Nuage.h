//
// Created by 33678 on 29/12/2026.
//

#ifndef GALERIE_NUAGE_H
#define GALERIE_NUAGE_H

#include "../outils/Vecteur2D.h"

Vecteur2D* lireNuage(const string& nomFichier, int& nbPoints);
Vecteur2D* pointsDansContour(Vecteur2D * points, int nbPoints, Vecteur2D* contour,int nbContour, int & nbPointsDansContour );
Vecteur2D* construireN2(Vecteur2D* pointsDansContours, int nbPointsDansContour, Vecteur2D* contour,int nbContour,int& nbPointsN2);
void minMax (Vecteur2D* points, int nbPoints, double & xmin, double & xmax, double & ymin, double & ymax);
void initialiserBoite(double xmin, double xmax, double ymin, double ymax, Vecteur2D* sommets);


#endif //GALERIE_NUAGE_H