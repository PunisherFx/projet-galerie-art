//
// Created by 33678 on 30/12/2026.
//

#include "Triangulation.h"
#include "Contour.h"
#include "Nuage.h"

Triangulation::Triangulation(const vector<Vecteur2D> & contour, const vector<Vecteur2D> & nuage)
    : trianglePlat(&longueur), planaire(&trianglePlat)
{
    const vector<Vecteur2D> N2 = construireN2(pointsDansContour(nuage, contour), contour);

    creerBoite(N2);
    for (const Vecteur2D & p : N2) insererPoint(p);
    nettoyer(contour);
}

/** 4.3.1 : g0 = 2 triangles qui forment un rectangle plus grand que tous les points */
void Triangulation::creerBoite(const vector<Vecteur2D> & points)
{
    vector<SommetT *> coins;
    for (const Vecteur2D & p : initialiserBoite(points)) coins.push_back(maTriangulation.creeSommet(p));

    creerTriangle(coins[0], coins[1], coins[2]);
    creerTriangle(coins[0], coins[2], coins[3]);
}

/** 5.1 et 5.2 : remplace le triangle qui contient le point par 3 triangles, puis les ameliore */
void Triangulation::insererPoint(const Vecteur2D & point)
{
    FaceT * face = trouverFaceContenant(point);
    Erreur::lanceSi(face == NULL, "aucun triangle ne contient le point " + (string) point);

    SommetT * s[3];
    AreteT * cote[3];
    for (int i = 0; i < 3; i++)
    {
        s[i] = face->sommet(i);
        cote[i] = face->contour[i].arete;
    }
    maTriangulation.effaceFace(face);

    SommetT * p = maTriangulation.creeSommet(point);
    for (int i = 0; i < 3; i++) creerTriangle(s[i], s[(i + 1) % 3], p);
    for (AreteT * a : cote) ameliorer(a, p);
}

/** 5.3 : ab est le cote oppose a p dans un triangle. On le remplace si les experts sont d'accord, puis on propage */
void Triangulation::ameliorer(AreteT * ab, SommetT * p)
{
    FaceT * f1 = maTriangulation.getFirstFaceParCondition(
        [=](const FaceT * f) { return f->contient(ab) && f->contient(p); });
    FaceT * f2 = maTriangulation.getFirstFaceParCondition(
        [=](const FaceT * f) { return f->contient(ab) && !f->contient(p); });

    if (f2 == NULL) return; // ab est au bord de la boite

    // f1 = (p, a, b) dans le sens direct, et c est le 3eme sommet de f2
    int i = 0, j = 0;
    while (f1->sommet(i) != p) i++;
    while (ab->contient(f2->sommet(j))) j++;
    SommetT * a = f1->sommet((i + 1) % 3);
    SommetT * b = f1->sommet((i + 2) % 3);
    SommetT * c = f2->sommet(j);

    if (!planaire.faitEchanger({p->info, a->info, c->info, b->info})) return;

    maTriangulation.effaceFace(f1);
    maTriangulation.effaceFace(f2);
    maTriangulation.effaceAreteIsolee(ab);
    creerTriangle(p, a, c);
    creerTriangle(p, c, b);

    ameliorer(maTriangulation.getAreteParSommets(a, c), p);
    ameliorer(maTriangulation.getAreteParSommets(c, b), p);
}

/** 4.3.3 : efface les triangles situes hors du contour, puis ce qui ne sert plus (dont les 4 coins de la boite) */
void Triangulation::nettoyer(const vector<Vecteur2D> & contour)
{
    maTriangulation.effaceToutesFacesParCondition([&contour](const FaceT * f)
    {
        const Vecteur2D centre = (f->sommet(0)->info + f->sommet(1)->info + f->sommet(2)->info) / 3;
        return !estDansContour(centre, contour);
    });
    maTriangulation.effaceToutesAretesIsolees();
    maTriangulation.effaceTousSommetsIsoles();
}

/** le point peut etre a l'interieur ou sur le bord du triangle. NULL si aucun triangle ne convient */
Face<int, int, Vecteur2D> * Triangulation::trouverFaceContenant(const Vecteur2D & point) const
{
    return maTriangulation.getFirstFaceParCondition([&point](const FaceT * f)
    {
        for (int i = 0; i < 3; i++)
            if (aire2(f->sommet(i)->info, f->sommet((i + 1) % 3)->info, point) < -1e-12) return false;
        return true;
    });
}

/** HYPOTHESE : (a,b,c) est dans le sens direct */
void Triangulation::creerTriangle(SommetT * a, SommetT * b, SommetT * c)
{
    AreteT * bord[3] = {getOuCreeArete(a, b), getOuCreeArete(b, c), getOuCreeArete(c, a)};
    maTriangulation.creeFace(0, bord);
}

Arete<int, Vecteur2D> * Triangulation::getOuCreeArete(SommetT * a, SommetT * b)
{
    AreteT * arete = maTriangulation.getAreteParSommets(a, b);
    return arete != NULL ? arete : maTriangulation.creeArete(0, a, b);
}
