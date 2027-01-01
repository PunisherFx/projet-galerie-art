#ifndef ARRONDIPL_H
#define ARRONDIPL_H

#include <AlgoCouverture.h>
#include "Simplexe.h"

#include <chrono>
#include <random>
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

        // Le programme lineaire du sujet : minimiser somme(x) avec xu + xv >= 1 pour chaque arete.
        // On resout son dual, car y = 0 est une solution de depart evidente :
        // maximiser somme(y) avec, pour chaque sommet, somme des y de ses aretes <= 1.
        const std::size_t m = aretes.size();

        std::vector<std::vector<double>> A(n, std::vector<double>(m, 0.0));
        std::vector<double> b(n, 1.0);
        std::vector<double> c(m, 1.0);

        // Si tous les b valent 1, il y a trop d'egalites et le simplexe peut tourner en boucle.
        // On ajoute donc un tout petit nombre au hasard a chacun (moins de 0.1 au total).
        // x reste optimal : il vaut 0, 1/2 ou 1, donc 2 valeurs differentes ont au moins 1/2 d'ecart.
        std::mt19937 hasard(1);
        for (double & bi : b)
            bi += 0.1 / n * hasard() / std::mt19937::max();

        for (std::size_t j = 0; j < m; ++j)
        {
            A[indices.at(aretes[j]->debut())][j] = 1.0;
            A[indices.at(aretes[j]->fin())][j] = 1.0;
        }

        // Resolution de la relaxation lineaire.
        const auto debut = std::chrono::steady_clock::now();
        const auto resultat = Simplexe::resoudre(A, b, c);
        const std::chrono::duration<double> duree = std::chrono::steady_clock::now() - debut;

        this->tempsPL = duree.count();
        this->borne = 0;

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
            // x est la solution duale du programme qu'on a resolu, et somme(x) est la borne.
            this->borne += resultat.duale[i];
            if (resultat.duale[i] >= 0.5 - EPS)
                couverture.push_back(sommets[i]);
        }

        return couverture;
    }
};

#endif