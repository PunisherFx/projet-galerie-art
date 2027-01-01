#ifndef OPTIMUMEXACT_H
#define OPTIMUMEXACT_H

#include <AlgoCouverture.h>
#include <GloutonDegreMax.h>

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

        // Elagage des branches non prometteuses.
        if (courante.size() +
            borneInferieure(aretes) >= meilleure.size())
        {
            return;
        }

        // Selection d'une arete non couverte.
        auto * arete = aretes.front();

        auto * u = arete->debut();
        auto * v = arete->fin();

        // Exploration d'une branche.
        auto explorer = [&](Sommet<T> * sommet)
        {
            courante.push_back(sommet);

            ListeAretes restantes;
            restantes.reserve(aretes.size());

            // Conserver uniquement les aretes
            // qui ne sont pas couvertes par ce sommet.
            for (auto * a : aretes)
            {
                if (a->debut() != sommet &&
                    a->fin() != sommet)
                {
                    restantes.push_back(a);
                }
            }

            rechercher(restantes, courante, meilleure);

            // Retour en arriere.
            courante.pop_back();
        };

        // Premiere branche : choisir u.
        explorer(u);

        // Deuxieme branche : choisir v.
        if (u != v)
            explorer(v);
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