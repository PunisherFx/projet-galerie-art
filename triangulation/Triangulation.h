//
// Created by 33678 on 30/12/2026.
//

#ifndef GALERIE_TRIANGULATION_H
#define GALERIE_TRIANGULATION_H
#include "BRep.h"
#include "Vecteur2D.h"

class Triangulation {
private:
    BRep<int, int, Vecteur2D> maTriangulation;


public:
    Triangulation();

    void initialiserTriangulation(double xmin, double xmax, double ymin, double ymax);
    void afficherStatistiques() const;
    bool estDansTriangle(const Vecteur2D& point, const Vecteur2D& A, const Vecteur2D& B, const Vecteur2D& C) const;
    Face<int, int, Vecteur2D>* trouverFaceContenant(const Vecteur2D& point);
    bool insererPoint(const Vecteur2D& point);
    bool estSurArete(const Vecteur2D& P, const Vecteur2D& A, const Vecteur2D& B) const;
    bool insererPointSurArete(const Vecteur2D& point);
    bool insererPoints(Vecteur2D* points, int nbPoints);
};


#endif //GALERIE_TRIANGULATION_H