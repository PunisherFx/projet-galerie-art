//
// Created by 33678 on 29/12/2026.
//

#include "Nuage.h"
#include "Contour.h"
#include <Lecture.h>

vector<Vecteur2D> lireNuage(const string & nomFichier)
{
    return lisListe<Vecteur2D>(nomFichier);
}

vector<Vecteur2D> pointsDansContour(const vector<Vecteur2D> & points, const vector<Vecteur2D> & contour)
{
    vector<Vecteur2D> resultat;
    for (const Vecteur2D & p : points)
        if (estDansContour(p, contour)) resultat.push_back(p);
    return resultat;
}

static bool memePoint(const Vecteur2D & p1, const Vecteur2D & p2)
{
    return (p1 - p2).norme() < 1e-6;
}

/** ajoute p a la liste s'il n'y est pas deja */
static void ajoutePoint(const Vecteur2D & p, vector<Vecteur2D> & liste)
{
    for (const Vecteur2D & q : liste)
        if (memePoint(p, q)) return;
    liste.push_back(p);
}

vector<Vecteur2D> construireN2(const vector<Vecteur2D> & pointsDansContours, const vector<Vecteur2D> & contour)
{
    vector<Vecteur2D> N2;
    for (const Vecteur2D & p : contour) ajoutePoint(p, N2);
    for (const Vecteur2D & p : pointsDansContours) ajoutePoint(p, N2);
    return N2;
}

void minMax(const vector<Vecteur2D> & points, Vecteur2D & basGauche, Vecteur2D & hautDroit)
{
    Erreur::lanceSi(points.empty(), "il n'y a aucun point");

    basGauche = hautDroit = points[0];
    for (const Vecteur2D & p : points) Vecteur2D::englobant(p, basGauche, hautDroit);
}

vector<Vecteur2D> initialiserBoite(const vector<Vecteur2D> & points)
{
    Vecteur2D a, c;
    minMax(points, a, c);
    a = a - Vecteur2D(1, 1);
    c = c + Vecteur2D(1, 1);
    return {a, Vecteur2D(c.x, a.y), c, Vecteur2D(a.x, c.y)};
}
