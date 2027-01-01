#ifndef ARRONDIPL_H
#define ARRONDIPL_H

#include <AlgoCouverture.h>
#include <Simplexe.h>
#include <map>
#include <random>

/**
 * On resout le programme lineaire : minimiser la somme des x, avec xu + xv >= 1 pour chaque arete u-v.
 * On garde ensuite les sommets dont le x vaut au moins 1/2.
 * */
template <class S, class T>
class ArrondiPL : public AlgoCouverture<S,T>
{
protected:
    vector<Sommet<T> *> resout(const Graphe<S,T> & graphe, Mesures & mesures) const override
    {
        vector<Sommet<T> *> couverture;
        if (graphe.nombreAretes() == 0) return couverture;

        const auto debut = chrono::steady_clock::now();
        const vector<double> x = resoutPL(graphe);
        mesures.tempsPL = secondesDepuis(debut);

        const auto sommets = graphe.sommets();
        for (size_t i = 0; i < sommets.size(); i++)
        {
            mesures.borneInferieure += x[i];
            if (x[i] >= 0.5 - 1e-6) couverture.push_back(sommets[i]); // 1e-6 : erreurs d'arrondi
        }
        return couverture;
    }

private:
    static vector<double> resoutPL(const Graphe<S,T> & graphe)
    {
        const auto sommets = graphe.sommets();
        const auto aretes = graphe.aretes();

        // Chaque sommet coute 1, plus un tres petit nombre au hasard : sans lui, il y a beaucoup d'egalites
        // et le simplexe est tres lent. L'optimum ne change pas, car ces nombres font moins de 0.1 au total
        // et 2 solutions de base (x = 0, 1/2 ou 1) de valeurs differentes ont au moins 1/2 d'ecart.
        mt19937 hasard(1);
        vector<double> couts;
        map<Sommet<T> *, int> numero;
        for (auto * s : sommets)
        {
            numero[s] = couts.size();
            couts.push_back(1 + 0.1 * hasard() / mt19937::max() / sommets.size());
        }

        Simplexe simplexe(couts, vector<double>(aretes.size(), 1));
        for (size_t i = 0; i < aretes.size(); i++)
            for (auto * s : aretes[i]->extremites) simplexe.ajouteCoefficient(i, numero[s], 1);
        return simplexe.resout();
    }
};

#endif
