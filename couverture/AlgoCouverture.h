#ifndef ALGOCOUVERTURE_H
#define ALGOCOUVERTURE_H

#include <Graphe.h>
#include <ExpertCOR.h>
#include <vector>

template <class S, class T>
class AlgoCouverture
{
public:
    virtual ~AlgoCouverture() = default;

    // Les sommets de la couverture appartiennent toujours au graphe.
    virtual std::vector<Sommet<T> *> calcule(const Graphe<S,T> & graphe) const = 0;

    // A appeler apres le chronometrage de l'algorithme.
    static void verifie(const Graphe<S,T> & graphe, const std::vector<Sommet<T> *> & couverture)
    {
        ExpertArete<S,T> arete;
        ExpertSommet<S,T> sommet(&arete);
        ExpertDoublon<S,T> doublon(&sommet);
        doublon.verifie(graphe, couverture);
    }
};

#endif
