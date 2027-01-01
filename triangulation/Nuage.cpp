//
// Created by 33678 on 29/12/2026.
//

#include "Nuage.h"
#include "Contour.h"

#include <fstream>
#include <iostream>

Vecteur2D* lireNuage(const string& nomFichier, int& nbPoints) {

    ifstream fichier(nomFichier);

    if (!fichier) {
        cerr << "Erreur ouverture fichier" << endl;
        return nullptr;
    }

    fichier >> nbPoints;

    Vecteur2D* points = new Vecteur2D[nbPoints];

    for (int i = 0; i < nbPoints; i++) {
        fichier >> points[i];
    }

    fichier.close();
    return points;
}

Vecteur2D* pointsDansContour(Vecteur2D * points, int nbPoints, Vecteur2D* contour,int nbContour, int & nbPointsDansContour ) {
    nbPointsDansContour = 0;
    int j = 0;

    for (int i = 0; i < nbPoints; i++) {
        if (estDansContour(points[i], contour, nbContour)) {
            nbPointsDansContour++;
        }
    }

    Vecteur2D* pointsDansContour = new Vecteur2D[nbPointsDansContour];

    for (int i = 0; i < nbPoints; i++) {
        if (estDansContour(points[i], contour, nbContour)) {
            pointsDansContour[j] = points[i];
            j++;
        }
    }
    return pointsDansContour;
}

bool memePoint(const Vecteur2D& p1, const Vecteur2D& p2) {
    const double epsilon = 1e-9;

    return abs(p1.x - p2.x) < epsilon &&
           abs(p1.y - p2.y) < epsilon;
}

Vecteur2D* construireN2(Vecteur2D* pointsDansContours, int nbPointsDansContour, Vecteur2D* contour,int nbContour,int& nbPointsN2) {
    Vecteur2D* N2 = new Vecteur2D[nbPointsDansContour + nbContour];
    nbPointsN2 = 0;

    for (int i = 0; i < nbContour; i++) {
        N2[nbPointsN2] = contour[i];
        nbPointsN2++;
    }

    for (int i = 0; i < nbPointsDansContour; i++) {
        bool dejaDedans = false;

        for (int j = 0; j < nbPointsN2; j++) {
            if (memePoint(pointsDansContours[i],N2[j])) {
                dejaDedans = true;
                break;
            }
        }
        if (!dejaDedans) {
            N2[nbPointsN2] = pointsDansContours[i];
            nbPointsN2++;
        }
    }
    return N2;

}

void minMax (Vecteur2D* points, int nbPoints, double & xmin, double & xmax, double & ymin, double & ymax) {
    xmin = points[0].x;
    xmax = points[0].x;
    ymin = points[0].y;
    ymax = points[0].y;
    for (int i = 1; i < nbPoints; i++) {
        if (points[i].x < xmin) xmin = points[i].x;
        if (points[i].x > xmax) xmax = points[i].x;
        if (points[i].y < ymin) ymin = points[i].y;
        if (points[i].y > ymax) ymax = points[i].y;
    }
}

void initialiserBoite(double xmin, double xmax, double ymin, double ymax, Vecteur2D* sommets) {
    sommets[0] = Vecteur2D(xmin,ymin);
    sommets[1] = Vecteur2D(xmax,ymin);
    sommets[2] = Vecteur2D(xmax,ymax);
    sommets[3] = Vecteur2D(xmin,ymax);
}