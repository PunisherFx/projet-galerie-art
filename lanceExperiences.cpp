// Lance les algorithmes sur 150 graphes et ecrit les resultats dans resultats.csv :
// 3 contours, 5 tailles (on garde 1 point du contour sur k) et 10 nuages de points par taille (graines 1 a 10)

#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <Lecture.h>
#include <GloutonDegreMax.h>
#include <GloutonCouplage.h>
#include <ArrondiPL.h>
#include <PrimalDual.h>
#include <OptimumExact.h>
#include "experiences/Nuage.h"
#include "triangulation/Triangulation.h"

using namespace std;

const int NB_GRAINES = 10;
const int MAX_SOMMETS_OPTIMUM = 90; // au dela, l'optimum exact est trop long

/** lance un algorithme sur un graphe et ecrit une ligne dans le fichier */
void mesure(const string & nom, const AlgoCouverture<int,Vecteur2D> & algo, const Graphe<int,Vecteur2D> & graphe,
            const string & debutLigne, ofstream & csv)
{
    auto debut = chrono::steady_clock::now();
    vector<Sommet<Vecteur2D> *> couverture = algo.calcule(graphe);
    chrono::duration<double> temps = chrono::steady_clock::now() - debut;

    algo.verifie(graphe, couverture);

    csv << debutLigne << "," << nom << "," << couverture.size() << "," << algo.borne << ","
        << algo.tempsPL << "," << temps.count() << endl;
}

int main()
{
    GloutonDegreMax<int,Vecteur2D> degre;
    GloutonCouplage<int,Vecteur2D> couplage;
    ArrondiPL<int,Vecteur2D> arrondiPL;
    PrimalDual<int,Vecteur2D> primalDual;
    OptimumExact<int,Vecteur2D> optimum;

    try
    {
        ofstream csv("resultats.csv");
        Erreur::lanceSi(!csv, "impossible de creer resultats.csv");
        csv << "contour,k,pas,graine,n,m,algo,taille,borne,tempsPL,temps" << endl;

        for (string musee : {"general", "anglesdroits", "circulaire"})
        {
            vector<Vecteur2D> complet = lisListe<Vecteur2D>("donnees/contour_" + musee + ".txt");

            for (int k : {32, 16, 8, 4, 2})
            {
                vector<Vecteur2D> contour = Nuage::simplifie(complet, k);
                double pas = Nuage::calculePas(contour);
                cout << musee << ", k = " << k << endl;

                for (int graine = 1; graine <= NB_GRAINES; graine++)
                {
                    vector<Vecteur2D> nuage = Nuage::cree(contour, pas, graine);

                    Triangulation triangulation;
                    triangulation.trianguler(contour.data(), contour.size(), nuage.data(), nuage.size());
                    const Graphe<int,Vecteur2D> & graphe = triangulation.getGraphe();

                    ostringstream ligne;
                    ligne << musee << "," << k << "," << pas << "," << graine << ","
                          << graphe.nombreSommets() << "," << graphe.nombreAretes();

                    mesure("degre", degre, graphe, ligne.str(), csv);
                    mesure("couplage", couplage, graphe, ligne.str(), csv);
                    mesure("arrondiPL", arrondiPL, graphe, ligne.str(), csv);
                    mesure("primalDual", primalDual, graphe, ligne.str(), csv);
                    if (graphe.nombreSommets() <= MAX_SOMMETS_OPTIMUM)
                        mesure("optimum", optimum, graphe, ligne.str(), csv);
                }
            }
        }
        cout << "termine : voir resultats.csv" << endl;
    }
    catch (const exception & e)
    {
        cerr << e.what() << endl;
        return 1;
    }
    return 0;
}
