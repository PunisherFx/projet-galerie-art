#ifndef ARRONDIPL_H
#define ARRONDIPL_H

#include <AlgoCouverture.h>
#include "Simplexe.h"

#include <vector>
#include <unordered_map>
#include <stdexcept>

template <class S, class T>
class ArrondiPL : public AlgoCouverture<S,T>
{
public:

    std::vector<Sommet<T> *> calcule(
        const Graphe<S,T>& graphe) const override
    {
        const auto sommets = graphe.sommets();
        const auto aretes = graphe.aretes();

        const std::size_t n = sommets.size();

        std::vector<Sommet<T> *> couverture;

        if (aretes.empty())
            return couverture;

        // Associer chaque sommet a un indice.
        std::unordered_map<Sommet<T> *, std::size_t> indices;

        for (std::size_t i = 0; i < n; ++i)
            indices[sommets[i]] = i;

        // Construction du programme lineaire.
        std::vector<std::vector<double>> A;
        std::vector<double> b;

        // Maximiser -somme(x) revient a minimiser somme(x).
        std::vector<double> c(n, -1.0);

        // Contraintes de couverture des aretes.
        for (auto * arete : aretes)
        {
            std::vector<double> ligne(n, 0.0);

            std::size_t i = indices.at(arete->debut());
            std::size_t j = indices.at(arete->fin());

            // xi + xj >= 1 devient -xi - xj <= -1.
            ligne[i] = -1.0;
            ligne[j] = -1.0;

            A.push_back(ligne);
            b.push_back(-1.0);
        }

        // Bornes superieures : xi <= 1.
        for (std::size_t i = 0; i < n; ++i)
        {
            std::vector<double> ligne(n, 0.0);

            ligne[i] = 1.0;

            A.push_back(ligne);
            b.push_back(1.0);
        }

        // Resolution de la relaxation lineaire.
        const auto resultat = Simplexe::resoudre(A, b, c);

        if (resultat.statut != Simplexe::Statut::OPTIMAL)
        {
            throw std::runtime_error(
                "Impossible de resoudre la relaxation lineaire"
            );
        }

        // Arrondi des variables au seuil de 0.5.
        constexpr double EPS = 1e-9;

        for (std::size_t i = 0; i < n; ++i)
        {
            if (resultat.solution[i] >= 0.5 - EPS)
                couverture.push_back(sommets[i]);
        }

        return couverture;
    }
};

#endif