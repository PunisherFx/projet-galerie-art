//
// Created by 33678 on 29/12/2026.
//

#include <iostream>
#include <Nuage.h>
#include <Contour.h>
#include <Triangulation.h>

using namespace std;

// affiche OK si le test est bon, ECHEC sinon
void verifie(const string & test, bool ok) { cout << (ok ? "OK     " : "ECHEC  ") << test << endl; }

double aireContour(const vector<Vecteur2D> & contour)
{
    double aire = 0;
    for (size_t i = 0; i < contour.size(); i++)
        aire += Vecteur2D::det(contour[i], contour[(i + 1) % contour.size()]) / 2;
    return fabs(aire);
}

double aireGraphe(const Triangulation::Maillage & g)
{
    double aire = 0;
    for (auto * l = g.lFaces; l != NULL; l = l->s)
        aire += aire2(l->v->sommet(0)->info, l->v->sommet(1)->info, l->v->sommet(2)->info) / 2;
    return aire;
}

void testContour()
{
    const vector<Vecteur2D> L = {Vecteur2D(0, 0), Vecteur2D(4, 0), Vecteur2D(4, 2), Vecteur2D(2, 2), Vecteur2D(2, 4), Vecteur2D(0, 4)};

    verifie("contour : point dedans", estDansContour(Vecteur2D(1, 3), L));
    verifie("contour : point dans l'angle rentrant", !estDansContour(Vecteur2D(3, 3), L));
    verifie("contour : point sur le bord", estDansContour(Vecteur2D(4, 1), L));
    verifie("contour : point dehors", !estDansContour(Vecteur2D(5, 1), L));
}

void testNuage()
{
    const vector<Vecteur2D> carre = {Vecteur2D(0, 0), Vecteur2D(4, 0), Vecteur2D(4, 4), Vecteur2D(0, 4)};
    const vector<Vecteur2D> dedans = pointsDansContour({Vecteur2D(2, 2), Vecteur2D(9, 9), Vecteur2D(4, 4)}, carre);

    verifie("nuage : on garde les points du contour", dedans.size() == 2);
    verifie("nuage : N2 sans doublon", construireN2(dedans, carre).size() == 5);

    const vector<Vecteur2D> boite = initialiserBoite(carre);
    verifie("nuage : boite plus grande", boite[0].x == -1 && boite[0].y == -1 && boite[2].x == 5 && boite[2].y == 5);
}

void testBRep()
{
    BRep<int, int, int> g;
    Sommet<int> * a = g.creeSommet(1), * b = g.creeSommet(2), * c = g.creeSommet(3), * d = g.creeSommet(4);
    Arete<int, int> * ab = g.creeArete(0, a, b), * bc = g.creeArete(0, b, c), * ca = g.creeArete(0, c, a);
    Arete<int, int> * cd = g.creeArete(0, c, d), * bd = g.creeArete(0, b, d);
    Arete<int, int> * abc[3] = {ab, bc, ca}, * cbd[3] = {bc, bd, cd};
    Face<int, int, int> * f1 = g.creeFace(1, abc), * f2 = g.creeFace(2, cbd);

    verifie("face : sommets dans l'ordre", f1->sommet(0) == a && f1->sommet(1) == b && f1->sommet(2) == c);
    verifie("face : arete partagee dans les 2 sens", f2->contour[0].debut() == c && bc->occ == 2);
    verifie("brep : recherche par clef", g.getFaceParClef(f1->clef) == f1);

    PElement<Face<int, int, int>> * voisines = g.facesAdjacentes(f1);
    verifie("brep : faces adjacentes", PElement<Face<int, int, int>>::taille(voisines) == 1 && voisines->v == f2);
    PElement<Face<int, int, int>>::efface1(voisines);

    g.effaceAreteCascade(ab);
    verifie("brep : arete effacee en cascade", ab == NULL && g.nombreFaces() == 1 && g.nombreAretes() == 4);
    g.effaceSommetCascade(d);
    verifie("brep : sommet efface en cascade", g.nombreFaces() == 0 && g.nombreAretes() == 2 && g.nombreSommets() == 3);
}

void testMusee(const string & nom)
{
    const vector<Vecteur2D> contour = lireNuage("donnees/contour_" + nom + ".txt");
    const Triangulation t(contour, lireNuage("donnees/nuage_" + nom + ".txt"));

    int f, a, s;
    verifie(nom + " : f + s - a = 1", t.graphe().conformiteEuler(f, a, s) == 1);
    verifie(nom + " : le graphe recouvre le contour", fabs(aireGraphe(t.graphe()) - aireContour(contour)) < 1e-6);

    bool dedans = true;
    for (const auto * sommet : t.graphe().sommets()) dedans = dedans && estDansContour(sommet->info, contour);
    verifie(nom + " : la boite est effacee", dedans);
    cout << "       " << s << " sommets, " << a << " aretes, " << f << " faces" << endl;
}

int main()
{
    testContour();
    testNuage();
    testBRep();
    for (const string nom : {"general", "anglesdroits", "circulaire"}) testMusee(nom);
    return 0;
}
