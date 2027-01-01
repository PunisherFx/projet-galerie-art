//
// Created by 33678 on 30/12/2026.
//

#ifndef GALERIE_TRIANGULATION_H
#define GALERIE_TRIANGULATION_H

#include <vector>
#include <BRep.h>
#include <Vecteur2D.h>
#include "ExpertDiagonale.h"

/**
 * Construit le graphe planaire qui recouvre l'interieur d'un contour, a partir d'un nuage de points
 * (algorithme incremental du document de M. Michel)
 * */
class Triangulation
{
public:
    typedef BRep<int, int, Vecteur2D> Maillage;

    Triangulation(const vector<Vecteur2D> & contour, const vector<Vecteur2D> & nuage);

    const Maillage & graphe() const { return maTriangulation; }

private:
    typedef Sommet<Vecteur2D> SommetT;
    typedef Arete<int, Vecteur2D> AreteT;
    typedef Face<int, int, Vecteur2D> FaceT;

    Maillage maTriangulation;

    // la chaine de responsabilite : planaire -> triangle plat -> longueur
    const ExpertLongueur longueur;
    const ExpertTrianglePlat trianglePlat;
    const ExpertPlanaire planaire;

    void creerBoite(const vector<Vecteur2D> & points);
    void insererPoint(const Vecteur2D & point);
    void ameliorer(AreteT * ab, SommetT * p);
    void nettoyer(const vector<Vecteur2D> & contour);

    FaceT * trouverFaceContenant(const Vecteur2D & point) const;
    void creerTriangle(SommetT * a, SommetT * b, SommetT * c);
    AreteT * getOuCreeArete(SommetT * a, SommetT * b);
};

#endif //GALERIE_TRIANGULATION_H
