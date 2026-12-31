#ifndef GLOUTONDEGREMAX_H
#define GLOUTONDEGREMAX_H

#include <AlgoCouverture.h>
#include <map>
#include <set>

template <class S, class T>
class GloutonDegreMax : public AlgoCouverture<S,T>
{
    struct Etat
    {
        Sommet<T> * sommet = nullptr;
        std::set<Arete<S,T> *> aretes;

        // Le set trie par degre decroissant, puis par clef croissante.
        std::pair<int,int> rang() const
        {
            return {-static_cast<int>(aretes.size()), sommet->clef};
        }
    };

public:
    std::vector<Sommet<T> *> calcule(const Graphe<S,T> & graphe) const override
    {
        std::map<int, Etat> etats;
        for (auto * a : graphe.aretes())
        {
            for (auto * s : a->extremites)
            {
                Etat & etat = etats[s->clef];
                etat.sommet = s;
                etat.aretes.insert(a);
            }
        }

        std::set<std::pair<int,int>> ordre;
        for (const auto & entree : etats) ordre.insert(entree.second.rang());

        std::vector<Sommet<T> *> couverture;
        while (!ordre.empty() && ordre.begin()->first < 0)
        {
            Etat & choisi = etats.at(ordre.begin()->second);
            couverture.push_back(choisi.sommet);

            // Une arete couverte disparait chez ses deux extremites.
            while (!choisi.aretes.empty())
            {
                auto * a = *choisi.aretes.begin();
                for (auto * s : a->extremites)
                {
                    Etat & etat = etats.at(s->clef);
                    ordre.erase(etat.rang());
                    etat.aretes.erase(a);
                    ordre.insert(etat.rang());
                }
            }
        }
        return couverture;
    }
};

#endif
