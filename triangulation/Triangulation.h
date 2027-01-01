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

    // 5.3 : AB est le cote oppose a P. On remplace AB par PC si PC est plus court
    void ameliorer(Arete<int, Vecteur2D>* AB, Sommet<Vecteur2D>* P);
    // 4.3.3 : efface tout ce qui est hors du contour
    void nettoyer(Vecteur2D* contour, int nbContour);
    // fait toutes les etapes : N2, boite, insertion des points, nettoyage
    bool trianguler(Vecteur2D* contour, int nbContour, Vecteur2D* nuage, int nbNuage);

    const BRep<int, int, Vecteur2D>& getGraphe() const { return maTriangulation; }
};


#endif //GALERIE_TRIANGULATION_H