#ifndef GLOUTONCOUPLAGE_H
#define GLOUTONCOUPLAGE_H

#include <AlgoCouverture.h>
#include <set>

/** Pour chaque arete non couverte, dans l'ordre de creation, on prend ses 2 sommets */
template <class S, class T>
class GloutonCouplage : public AlgoCouverture<S,T>
{
protected:
    vector<Sommet<T> *> resout(const Graphe<S,T> & graphe, Mesures &) const override
    {
        vector<Sommet<T> *> couverture;
        set<Sommet<T> *> choisis;

        for (auto * a : graphe.aretes())
        {
            if (choisis.count(a->debut()) || choisis.count(a->fin())) continue; // deja couverte

            for (auto * s : a->extremites)
            {
                choisis.insert(s);
                couverture.push_back(s);
            }
        }
        return couverture;
    }
};

#endif
