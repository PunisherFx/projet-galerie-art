// Dessine le musee, le graphe et les gardiens (en rouge).
// Le serveur de dessin Java doit etre lance avant, cf. README.md
//
// usage : galerie [musee] [algorithme]      exemple : galerie circulaire primalDual

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <Lecture.h>
#include <Fenetre.h>
#include <GloutonDegreMax.h>
#include <GloutonCouplage.h>
#include <ArrondiPL.h>
#include <PrimalDual.h>
#include "triangulation/Triangulation.h"

using namespace std;

int main(int argc, char * argv[])
{
    string musee = "general";
    string nomAlgo = "degre";
    if (argc > 1) musee = argv[1];
    if (argc > 2) nomAlgo = argv[2];

    GloutonDegreMax<int,Vecteur2D> degre;
    GloutonCouplage<int,Vecteur2D> couplage;
    ArrondiPL<int,Vecteur2D> arrondiPL;
    PrimalDual<int,Vecteur2D> primalDual;

    map<string, AlgoCouverture<int,Vecteur2D> *> algos;
    algos["degre"] = &degre;
    algos["couplage"] = &couplage;
    algos["arrondiPL"] = &arrondiPL;
    algos["primalDual"] = &primalDual;

    try
    {
        Erreur::lanceSi(algos.count(nomAlgo) == 0, "algorithme inconnu : " + nomAlgo);

        // 1. Construire le graphe
        vector<Vecteur2D> contour = lisListe<Vecteur2D>("donnees/contour_" + musee + ".txt");
        vector<Vecteur2D> nuage = lisListe<Vecteur2D>("donnees/nuage_" + musee + ".txt");

        Triangulation triangulation;
        triangulation.trianguler(contour.data(), contour.size(), nuage.data(), nuage.size());
        triangulation.afficherStatistiques();

        // 2. Chercher les gardiens
        vector<Sommet<Vecteur2D> *> gardiens = algos[nomAlgo]->calcule(triangulation.getGraphe());
        cout << nomAlgo << " : " << gardiens.size() << " gardiens" << endl;

        // 3. Dessiner
        Vecteur2D basGauche = contour[0], hautDroit = contour[0];
        for (const Vecteur2D & p : contour) Vecteur2D::englobant(p, basGauche, hautDroit);

        Fenetre fenetre("Musee " + musee + " : " + to_string(gardiens.size()) + " gardiens (" + nomAlgo + ")",
                        basGauche, hautDroit);
        triangulation.getGraphe().dessine(fenetre);
        fenetre.dessineContour(contour, Pinceau("#8a7968", 3));

        fenetre.pinceauSommets = Pinceau("#c0392b", 4);
        for (auto * gardien : gardiens) gardien->dessine(fenetre);
    }
    catch (const exception & e)
    {
        cerr << e.what() << endl;
        return 1;
    }
    return 0;
}
