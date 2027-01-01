#ifndef OPTIMUMEXACT_H
#define OPTIMUMEXACT_H

#include <AlgoCouverture.h>
#include <GloutonDegreMax.h>

#include <map>
#include <vector>
#include <unordered_set>

template <class S, class T>
class OptimumExact : public AlgoCouverture<S,T>
{
private:

    using ListeSommets = std::vector<Sommet<T> *>;
    using ListeAretes = std::vector<Arete<S,T> *>;

    // Calcul d'une borne inferieure
    // a partir d'un couplage maximal.
    static std::size_t borneInferieure(
        const ListeAretes& aretes)
    {
        std::unordered_set<Sommet<T> *> utilises;

        std::size_t borne = 0;

        for (auto * arete : aretes)
        {
            auto * u = arete->debut();
            auto * v = arete->fin();

            if (!utilises.count(u) &&
                !utilises.count(v))
            {
                utilises.insert(u);
                utilises.insert(v);

                ++borne;
            }
        }

        return borne;
    }

    // Recherche recursive de la couverture minimale.
    static void rechercher(
        const ListeAretes& aretes,
        ListeSommets& courante,
        ListeSommets& meilleure)
    {
        // Toutes les aretes sont couvertes.
        if (aretes.empty())
        {
            if (courante.size() < meilleure.size())
                meilleure = courante;

            return;
        }

        // Selection d'un sommet de degre maximum : on retient ses voisins.
        std::map<int, ListeSommets> voisins;

        for (auto * a : aretes)
        {
            voisins[a->debut()->clef].push_back(a->fin());
            voisins[a->fin()->clef].push_back(a->debut());
        }

        Sommet<T> * u = aretes.front()->debut();

        for (auto * a : aretes)
            for (auto * s : a->extremites)
                if (voisins[s->clef].size() > voisins[u->clef].size())
                    u = s;

        // Un sommet couvre au plus degre aretes : il faut encore
        // au moins aretes / degre sommets (arrondi au dessus).
        std::size_t degre = voisins[u->clef].size();
        std::size_t encore = (aretes.size() + degre - 1) / degre;

        // Elagage des branches non prometteuses.
        if (courante.size() + encore >= meilleure.size() ||
            courante.size() + borneInferieure(aretes) >= meilleure.size())
        {
            return;
        }

        // Exploration d'une branche.
        auto explorer = [&](const ListeSommets& choisis)
        {
            for (auto * sommet : choisis)
                courante.push_back(sommet);

            ListeAretes restantes;
            restantes.reserve(aretes.size());

            // Conserver uniquement les aretes
            // qui ne sont pas couvertes par ces sommets.
            for (auto * a : aretes)
            {
                bool couverte = false;

                for (auto * sommet : choisis)
                    if (a->contient(sommet))
                        couverte = true;

                if (!couverte)
                    restantes.push_back(a);
            }

            rechercher(restantes, courante, meilleure);

            // Retour en arriere.
            for (std::size_t i = 0; i < choisis.size(); ++i)
                courante.pop_back();
        };

        // Premiere branche : choisir u.
        explorer({u});

        // Deuxieme branche : ne pas choisir u, donc choisir tous ses voisins.
        explorer(voisins[u->clef]);
    }

public:

    ListeSommets calcule(
        const Graphe<S,T>& graphe) const override
    {
        // Premiere solution obtenue par un glouton.
        GloutonDegreMax<S,T> glouton;

        ListeSommets meilleure = glouton.calcule(graphe);

        ListeSommets courante;

        const auto aretes = graphe.aretes();

        // Recherche de la solution optimale.
        rechercher(aretes, courante, meilleure);

        return meilleure;
    }
};

#endif