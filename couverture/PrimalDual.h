#ifndef PRIMALDUAL_H
#define PRIMALDUAL_H

#include <AlgoCouverture.h>
#include <vector>
#include <unordered_map>
#include <algorithm>

template <class S, class T>
class PrimalDual : public AlgoCouverture<S,T>
{
public:

    std::vector<Sommet<T> *> calcule(
        const Graphe<S,T>& graphe) const override
    {
        std::vector<Sommet<T> *> couverture;

        // Somme des y : c'est une borne inferieure de l'optimum.
        this->borne = 0;

        // Budget restant de chaque sommet.
        std::unordered_map<Sommet<T> *, double> budget;

        // Initialisation des couts unitaires.
        for (auto * sommet : graphe.sommets())
            budget[sommet] = 1.0;

        constexpr double EPS = 1e-9;

        // Parcours des aretes du graphe.
        for (auto * arete : graphe.aretes())
        {
            auto * u = arete->debut();
            auto * v = arete->fin();

            // Ignorer les aretes deja couvertes.
            if (budget.at(u) <= EPS || budget.at(v) <= EPS)
                continue;

            // Augmentation de la variable duale
            // associee a cette arete.
            double delta = std::min(
                budget.at(u),
                budget.at(v)
            );

            this->borne += delta;

            // Mise a jour des budgets.
            budget.at(u) -= delta;

            if (u != v)
                budget.at(v) -= delta;

            // Selection des sommets satures.
            if (budget.at(u) <= EPS)
                couverture.push_back(u);

            if (u != v && budget.at(v) <= EPS)
                couverture.push_back(v);
        }

        return couverture;
    }
};

#endif