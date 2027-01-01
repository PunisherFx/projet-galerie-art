#ifndef GLOUTONCOUPLAGE_H
#define GLOUTONCOUPLAGE_H

#include <AlgoCouverture.h>
#include <algorithm>
#include <unordered_set>

template <class S, class T>
class GloutonCouplage : public AlgoCouverture<S,T>
{
public:
    std::vector<Sommet<T> *> calcule(const Graphe<S,T> & graphe) const override
    {
        std::vector<Sommet<T> *> couverture;
        std::unordered_set<Sommet<T> *> choisis;

        auto libre = [&choisis](const Arete<S,T> * a)
        {
            return !choisis.count(a->debut()) && !choisis.count(a->fin());
        };

        // On reprend la recherche juste apres la derniere arete choisie.
        auto aretes = graphe.aretes();
        auto iterateur = aretes.begin();
        while (iterateur != aretes.end())
        {
            for (auto * s : (*iterateur)->extremites)
            {
                choisis.insert(s);
                couverture.push_back(s);
            }
            iterateur = std::find_if(iterateur + 1, aretes.end(), libre);
        }
        // Une boucle a deux fois le meme sommet.
        couverture.erase(std::unique(couverture.begin(), couverture.end()), couverture.end());
        return couverture;
    }
};

#endif
