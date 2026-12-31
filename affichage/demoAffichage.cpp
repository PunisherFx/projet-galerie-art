/*
 * demoAffichage.cpp
 *
 * Dessine la figure 1 du sujet de M. Lucarelli, puis un contour de M. Michel avec son nuage de points.
 * Le serveur Java doit être lancé avant. Le programme se lance depuis la racine du projet.
 */

#include <iostream>
#include <string>
#include <vector>
#include <Erreur.h>
#include <Lecture.h>
#include <Graphe.h>
#include <Fenetre.h>

using namespace std;

/** le fichier du graphe ne contient que des numéros : les positions sont relevées sur la figure du sujet */
const vector<Vecteur2D> POSITIONS = {
Vecteur2D(236, 180), Vecteur2D(307, 227), Vecteur2D(388, 227), Vecteur2D(463, 199), Vecteur2D(269, 109), Vecteur2D(341, 146),
Vecteur2D(406, 142), Vecteur2D(473, 114), Vecteur2D(284, 38), Vecteur2D(360, 66), Vecteur2D(435, 52) };

const vector<Vecteur2D> MURS = {
Vecteur2D(307, 251), Vecteur2D(393, 251), Vecteur2D(487, 212), Vecteur2D(487, 161), Vecteur2D(501, 114),
Vecteur2D(459, 15), Vecteur2D(360, 52), Vecteur2D(279, 15), Vecteur2D(253, 109), Vecteur2D(213, 194) };

/** fenêtre juste assez grande pour montrer tous les points */
Fenetre ouvre(const string & titre, const vector<Vecteur2D> & points)
{
Vecteur2D basGauche = points.at(0), hautDroit = points.at(0);
for (const Vecteur2D & p : points) Vecteur2D::englobant(p, basGauche, hautDroit);
return Fenetre(titre, basGauche, hautDroit);
}

void dessineFigure1()
{
ifstream fichier("donnees/graphe_figure1.txt");
Erreur::lanceSi(!fichier, "impossible d'ouvrir donnees/graphe_figure1.txt, lancez le programme depuis la racine");
Graphe<string,int> lu;
fichier >> lu;

// même graphe, mais l'info d'un sommet est maintenant sa position. info = numéro du sommet, à partir de 1
Graphe<string,Vecteur2D> g;
for (const Sommet<int> * s : lu.sommets()) g.creeSommet(POSITIONS.at(s->info - 1), s->clef);
for (const Arete<string,int> * a : lu.aretes())
  g.creeArete(a->info, g.getSommetParClef(a->debut()->clef), g.getSommetParClef(a->fin()->clef));

Fenetre fenetre = ouvre("Figure 1 : 6 gardiens", MURS);
fenetre.dessineContour(MURS, Pinceau("#8a7968", 4));

fenetre.pinceauSommets = Pinceau("#1f4e79", 6);
g.dessine(fenetre);

// la couverture C est redessinée par-dessus en rouge. Plus tard, elle viendra des algorithmes
fenetre.pinceauSommets = Pinceau("#c0392b", 10);
for (int numero : {2, 3, 5, 7, 8, 10}) g.getSommetParClef(numero - 1)->dessine(fenetre);

for (const Sommet<int> * s : lu.sommets()) fenetre.ecrit(to_string(s->info), POSITIONS.at(s->info - 1) + Vecteur2D(6, 6), Pinceau("#000000", 12));
}

void dessineContourMusee()
{
const vector<Vecteur2D> contour = lisListe<Vecteur2D>("donnees/contour_general.txt");
Fenetre fenetre = ouvre("Contour général", contour);
fenetre.dessineContour(contour, Pinceau("#8a7968", 2));
for (const Vecteur2D & p : lisListe<Vecteur2D>("donnees/nuage_general.txt")) fenetre.dessineCroix(p, Pinceau("#2e86c1", 3));
}

int main()
{
try
  {
  dessineFigure1();
  dessineContourMusee();
  }
catch (const exception & e)
  {
  cerr << e.what() << endl;
  return 1;
  }
return 0;
}
