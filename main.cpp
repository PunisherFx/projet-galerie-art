/*
 * main.cpp
 *
 * Dessine le contour P du musee, le graphe g et les gardiens C (en rouge).
 * Le serveur de dessin Java doit etre lance avant (voir README.md)
 *
 * usage : galerie [musee] [algorithme]
 *         musee = general, anglesdroits ou circulaire
 *         algorithme = degre, couplage, arrondiPL ou primalDual
 */

#include <iostream>
#include <string>
#include <vector>
#include <Algorithmes.h>
#include <Fenetre.h>
#include <Nuage.h>
#include <Triangulation.h>

using namespace std;

int main(int argc, char * argv[])
{
    const string musee = argc > 1 ? argv[1] : "general";
    const string nomAlgo = argc > 2 ? argv[2] : "degre";

    try
    {
        const auto algorithmes = creeAlgorithmes<int,Vecteur2D>();
        Erreur::lanceSi(!algorithmes.count(nomAlgo), "algorithme inconnu : " + nomAlgo);

        const vector<Vecteur2D> P = lireNuage("donnees/contour_" + musee + ".txt");
        const Triangulation t(P, lireNuage("donnees/nuage_" + musee + ".txt"));
        const auto & g = t.graphe();

        Mesures mesures;
        const auto C = algorithmes.at(nomAlgo)->execute(g, mesures);

        cout << "musee " << musee << " : " << g.nombreSommets() << " sommets, " << g.nombreAretes() << " aretes, "
             << g.nombreFaces() << " faces" << endl;
        cout << nomAlgo << " : " << C.size() << " gardiens en " << mesures.temps << " s" << endl;
        if (mesures.borneInferieure > 0) cout << "il en faut au moins " << mesures.borneInferieure << endl;

        Vecteur2D basGauche, hautDroit;
        minMax(P, basGauche, hautDroit);

        Fenetre fenetre("Musee " + musee + " : " + to_string(C.size()) + " gardiens (" + nomAlgo + ")", basGauche, hautDroit);
        g.dessine(fenetre);
        fenetre.dessineContour(P, Pinceau("#8a7968", 3));

        fenetre.pinceauSommets = Pinceau("#c0392b", 4);
        for (const auto * gardien : C) gardien->dessine(fenetre);
    }
    catch (const exception & e) { cerr << e.what() << endl; return 1; }
    return 0;
}
