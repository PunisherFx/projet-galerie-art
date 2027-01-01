
#ifndef SIMPLEXE_H
#define SIMPLEXE_H

#include <vector>

class Simplexe
{
public:
    enum class Statut
    {
        OPTIMAL,
        INFAISABLE,
        NON_BORNE
    };

    struct Resultat
    {
        Statut statut;
        double valeur;
        std::vector<double> solution;
        std::vector<double> duale; // solution du programme dual, une valeur par contrainte
    };

    static Resultat resoudre(
        const std::vector<std::vector<double>>& A,
        const std::vector<double>& b,
        const std::vector<double>& c
    );
};

#endif
