
#include "Simplexe.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace
{
    constexpr double EPS = 1e-9;

    struct Tableau
    {
        std::vector<std::vector<double>> valeurs;
        std::vector<size_t> base;
        size_t colonnes;

        Tableau(size_t m, size_t n)
            : valeurs(m + 1, std::vector<double>(n + 1, 0.0)),
              base(m), colonnes(n)
        {
        }

        // Operation de pivot de Gauss-Jordan.
        void pivoter(size_t ligne, size_t colonne)
        {
            double pivot = valeurs[ligne][colonne];

            for (size_t j = 0; j <= colonnes; ++j)
                valeurs[ligne][j] /= pivot;

            for (size_t i = 0; i < valeurs.size(); ++i)
            {
                if (i == ligne)
                    continue;

                double facteur = valeurs[i][colonne];

                // Rien a soustraire : on gagne beaucoup de temps.
                if (facteur == 0.0)
                    continue;

                for (size_t j = 0; j <= colonnes; ++j)
                    valeurs[i][j] -= facteur * valeurs[ligne][j];

                valeurs[i][colonne] = 0.0;
            }

            base[ligne] = colonne;
        }

        // Construit la ligne de la fonction objectif.
        void objectif(const std::vector<double>& couts)
        {
            auto& obj = valeurs.back();

            std::fill(obj.begin(), obj.end(), 0.0);

            for (size_t j = 0; j < colonnes; ++j)
                obj[j] = -couts[j];

            for (size_t i = 0; i < base.size(); ++i)
            {
                double coefficient = couts[base[i]];

                for (size_t j = 0; j <= colonnes; ++j)
                    obj[j] += coefficient * valeurs[i][j];
            }
        }

        // Retourne false si le probleme est non borne.
        bool optimiser(size_t limite)
        {
            while (true)
            {
                size_t entrante = limite;
                double minimum = -EPS;

                // On prend la colonne qui ameliore le plus l'objectif (regle de Dantzig).
                for (size_t j = 0; j < limite; ++j)
                {
                    if (valeurs.back()[j] < minimum)
                    {
                        entrante = j;
                        minimum = valeurs.back()[j];
                    }
                }

                // Aucun coefficient negatif : optimum atteint.
                if (entrante == limite)
                    return true;

                size_t sortante = base.size();

                double ratioMin =
                    std::numeric_limits<double>::infinity();

                for (size_t i = 0; i < base.size(); ++i)
                {
                    if (valeurs[i][entrante] <= EPS)
                        continue;

                    double ratio =
                        std::max(0.0, valeurs[i][colonnes])
                        / valeurs[i][entrante];

                    if (sortante == base.size()
                        || ratio < ratioMin - EPS
                        || (std::abs(ratio - ratioMin) <= EPS
                            && base[i] < base[sortante]))
                    {
                        ratioMin = ratio;
                        sortante = i;
                    }
                }

                if (sortante == base.size())
                    return false;

                pivoter(sortante, entrante);
            }
        }

        // Retire les variables artificielles de la base.
        void retirerArtificielles(size_t limite)
        {
            size_t i = 0;

            while (i < base.size())
            {
                if (base[i] < limite)
                {
                    ++i;
                    continue;
                }

                size_t j = 0;

                for (; j < limite; ++j)
                {
                    bool horsBase =
                        std::find(base.begin(), base.end(), j)
                        == base.end();

                    if (horsBase && std::abs(valeurs[i][j]) > EPS)
                        break;
                }

                if (j < limite)
                {
                    valeurs[i][colonnes] = 0.0;
                    pivoter(i, j);
                    ++i;
                }
                else
                {
                    // Contrainte redondante.
                    valeurs.erase(valeurs.begin() + i);
                    base.erase(base.begin() + i);
                }
            }
        }
    };
}

Simplexe::Resultat Simplexe::resoudre(
    const std::vector<std::vector<double>>& A,
    const std::vector<double>& b,
    const std::vector<double>& c)
{
    size_t m = b.size();
    size_t n = c.size();

    // Verification des dimensions.
    if (A.size() != m)
        throw std::invalid_argument("Dimensions de A et b incompatibles");

    for (const auto& ligne : A)
    {
        if (ligne.size() != n)
            throw std::invalid_argument("Dimensions de A et c incompatibles");
    }

    size_t artificielles = 0;

    for (double bi : b)
    {
        if (bi < 0.0)
            ++artificielles;
    }

    size_t limite = n + m;
    size_t total = limite + artificielles;

    Tableau tableau(m, total);

    size_t prochaineArtificielle = limite;

    // Construction du tableau initial.
    for (size_t i = 0; i < m; ++i)
    {
        double signe = b[i] < 0.0 ? -1.0 : 1.0;

        for (size_t j = 0; j < n; ++j)
            tableau.valeurs[i][j] = signe * A[i][j];

        tableau.valeurs[i][n + i] = signe;
        tableau.valeurs[i][total] = signe * b[i];

        if (b[i] < 0.0)
        {
            tableau.valeurs[i][prochaineArtificielle] = 1.0;
            tableau.base[i] = prochaineArtificielle++;
        }
        else
        {
            tableau.base[i] = n + i;
        }
    }

    // Phase 1 : recherche d'une solution realisable.
    if (artificielles > 0)
    {
        std::vector<double> couts(total, 0.0);

        for (size_t j = limite; j < total; ++j)
            couts[j] = -1.0;

        tableau.objectif(couts);

        if (!tableau.optimiser(total))
            throw std::runtime_error("Erreur pendant la phase 1");

        if (tableau.valeurs.back()[total] < -EPS)
            return {Statut::INFAISABLE, 0.0, {}, {}};

        tableau.retirerArtificielles(limite);
    }

    // Phase 2 : optimisation de la fonction objectif.
    std::vector<double> couts(total, 0.0);

    std::copy(c.begin(), c.end(), couts.begin());

    tableau.objectif(couts);

    if (!tableau.optimiser(limite))
    {
        return {
            Statut::NON_BORNE,
            std::numeric_limits<double>::infinity(),
            {},
            {}
        };
    }

    // Recuperation de la solution optimale.
    std::vector<double> solution(n, 0.0);

    for (size_t i = 0; i < tableau.base.size(); ++i)
    {
        if (tableau.base[i] < n)
        {
            double v = tableau.valeurs[i][total];

            solution[tableau.base[i]] =
                std::abs(v) < EPS ? 0.0 : v;
        }
    }

    double valeur = tableau.valeurs.back()[total];

    // La solution duale se lit dans la ligne objectif, sous les variables d'ecart.
    std::vector<double> duale(m);

    for (size_t i = 0; i < m; ++i)
        duale[i] = tableau.valeurs.back()[n + i];

    return {Statut::OPTIMAL, valeur, solution, duale};
}
