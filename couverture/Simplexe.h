#ifndef SIMPLEXE_H
#define SIMPLEXE_H

#include <algorithm>
#include <cmath>
#include <vector>
#include <Erreur.h>

/**
 * Methode du simplexe. Resout le programme lineaire :
 *
 *    minimiser  c.x   avec  A x >= b   et  x >= 0      (il faut c >= 0)
 *
 * x = 0 n'est pas une solution realisable, on ne peut donc pas partir de la.
 * On applique le simplexe au programme dual, ou y = 0 est realisable :
 *
 *    maximiser  b.y   avec  tA y <= c  et  y >= 0
 *
 * A la fin, x se lit dans la ligne objectif, dans les colonnes des variables d'ecart.
 * */
class Simplexe
{
    static constexpr double EPS = 1e-9;

    int n, m;                  // n variables x, m contraintes
    vector<vector<double>> t;  // n lignes : tA | identite | c, puis la ligne objectif : -b | 0 | 0

    /** la colonne qui ameliore le plus l'objectif */
    int colonneEntrante() const
    {
        int j = 0;
        for (int k = 1; k < n + m; k++) if (t[n][k] < t[n][j]) j = k;
        return j;
    }

    /** la ligne qui limite le plus l'augmentation de la variable j */
    int ligneSortante(const int j) const
    {
        int r = -1;
        for (int i = 0; i < n; i++)
            if (t[i][j] > EPS && (r == -1 || t[i][n + m] / t[i][j] < t[r][n + m] / t[r][j])) r = i;

        Erreur::lanceSi(r == -1, "le programme lineaire n'a pas de solution");
        return r;
    }

    /** pivot de Gauss : la variable j entre dans la base a la ligne r */
    void pivote(const int r, const int j)
    {
        const double pivot = t[r][j];
        vector<int> nonNuls; // la ligne r contient surtout des 0 : on ne calcule que les autres colonnes
        for (int k = 0; k <= n + m; k++)
            if (fabs(t[r][k]) > 1e-12)
            {
                t[r][k] /= pivot;
                nonNuls.push_back(k);
            }

        for (int i = 0; i <= n; i++)
            if (i != r && t[i][j] != 0)
            {
                const double coefficient = t[i][j];
                for (int k : nonNuls) t[i][k] -= coefficient * t[r][k];
                t[i][j] = 0;
            }
    }

public:

    /** A est remplie de 0. On la complete ensuite avec ajouteCoefficient */
    Simplexe(const vector<double> & c, const vector<double> & b)
        : n(c.size()), m(b.size()), t(n + 1, vector<double>(n + m + 1, 0))
    {
        for (int i = 0; i < n; i++)
        {
            t[i][m + i] = 1;
            t[i][n + m] = c[i];
        }
        for (int j = 0; j < m; j++) t[n][j] = -b[j];
    }

    /** A[contrainte][variable] = valeur */
    void ajouteCoefficient(const int contrainte, const int variable, const double valeur)
    {
        t[variable][contrainte] = valeur;
    }

    /** retourne x, une solution optimale */
    vector<double> resout()
    {
        int j = colonneEntrante();
        while (t[n][j] < -EPS)
        {
            pivote(ligneSortante(j), j);
            j = colonneEntrante();
        }
        return vector<double>(t[n].begin() + m, t[n].begin() + m + n);
    }
};

#endif
