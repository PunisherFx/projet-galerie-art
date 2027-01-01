/*
 * lanceExperiences.cpp
 *
 * Lance les algorithmes sur beaucoup de graphes et ecrit les resultats dans resultats.csv
 * usage : lanceExperiences        (k = 32, 16, 8, 4 et 2)
 *         lanceExperiences 8 4    (seulement les k donnes)
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <Algorithmes.h>
#include <GenerateurNuage.h>
#include <Nuage.h>
#include <OptimumExact.h>
#include <Triangulation.h>

using namespace std;

const int NB_GRAINES = 10;
const int MAX_SOMMETS_PL = 2000;      // au dela, le programme lineaire prend trop de memoire
const int MAX_SOMMETS_OPTIMUM = 90;   // au dela, l'optimum exact est trop long

/** lance un algorithme sur un graphe, et ecrit une ligne */
void mesure(const string & nom, const AlgoCouverture<int,Vecteur2D> & algo, const Triangulation::Maillage & g,
            const string & debutLigne, ostream & csv)
{
    Mesures mesures;
    const size_t taille = algo.execute(g, mesures).size();
    csv << debutLigne << "," << nom << "," << taille << "," << mesures.borneInferieure << ","
        << mesures.tempsPL << "," << mesures.temps << endl;
}

int main(int argc, char * argv[])
{
    vector<int> pasDuContour;
    for (int i = 1; i < argc; i++) pasDuContour.push_back(atoi(argv[i]));
    if (pasDuContour.empty()) pasDuContour = {32, 16, 8, 4, 2};

    try
    {
        ofstream csv("resultats.csv");
        Erreur::lanceSi(!csv, "impossible de creer resultats.csv");
        csv << "contour,k,pas,graine,n,m,algo,taille,borne,tempsPL,temps" << endl;

        const auto algorithmes = creeAlgorithmes<int,Vecteur2D>();
        const OptimumExact<int,Vecteur2D> optimum;

        for (const string nom : {"general", "anglesdroits", "circulaire"})
        {
            const vector<Vecteur2D> complet = lireNuage("donnees/contour_" + nom + ".txt");

            for (int k : pasDuContour)
            {
                const vector<Vecteur2D> contour = GenerateurNuage::simplifie(complet, k);
                const double pas = GenerateurNuage::calculePas(contour);
                cout << nom << ", k = " << k << endl;

                for (int graine = 1; graine <= NB_GRAINES; graine++)
                {
                    const Triangulation t(contour, GenerateurNuage::cree(contour, pas, graine));
                    const int n = t.graphe().nombreSommets();

                    ostringstream ligne;
                    ligne << nom << "," << k << "," << pas << "," << graine << "," << n << "," << t.graphe().nombreAretes();

                    for (const auto & a : algorithmes)
                        if (a.first != "arrondiPL" || n <= MAX_SOMMETS_PL) mesure(a.first, *a.second, t.graphe(), ligne.str(), csv);
                    if (n <= MAX_SOMMETS_OPTIMUM) mesure("optimum", optimum, t.graphe(), ligne.str(), csv);
                }
            }
        }
        cout << "termine : voir resultats.csv" << endl;
    }
    catch (const exception & e) { cerr << e.what() << endl; return 1; }
    return 0;
}
