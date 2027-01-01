#ifndef PRIMALDUAL_H
#define PRIMALDUAL_H

#include <AlgoCouverture.h>
#include <algorithm>
#include <map>

/**
 * Pour chaque arete non couverte, on augmente son y jusqu'a ce qu'un de ses sommets soit sature
 * (somme des y de ses aretes = 1). Les sommets satures forment la couverture.
 * */
template <class S, class T>
class PrimalDual : public AlgoCouverture<S,T>
{
protected:
    vector<Sommet<T> *> resout(const Graphe<S,T> & graphe, Mesures & mesures) const override
    {
        vector<Sommet<T> *> couverture;

        map<Sommet<T> *, double> reste; // reste = 1 - somme des y des aretes du sommet
        for (auto * s : graphe.sommets()) reste[s] = 1;

        for (auto * a : graphe.aretes())
        {
            const double y = min(reste[a->debut()], reste[a->fin()]);
            if (y == 0) continue; // un des 2 sommets est sature : l'arete est deja couverte

            mesures.borneInferieure += y; // la somme des y est une borne inferieure de l'optimum
            for (auto * s : a->extremites)
            {
                reste[s] -= y;
                if (reste[s] == 0) couverture.push_back(s);
            }
        }
        return couverture;
    }
};

#endif
