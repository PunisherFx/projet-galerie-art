#ifndef ALGOCOUVERTURE_H
#define ALGOCOUVERTURE_H

#include <Graphe.h>
#include <ExpertCOR.h>
#include <chrono>
#include <vector>

/** ce qu'on mesure pendant un algorithme */
struct Mesures
{
    double borneInferieure = 0; // borne inferieure de l'optimum, 0 si l'algorithme n'en donne pas
    double tempsPL = 0;         // temps de resolution du programme lineaire seul, en secondes
    double temps = 0;           // temps total de l'algorithme, en secondes
};

inline double secondesDepuis(const chrono::steady_clock::time_point & debut)
{
    return chrono::duration<double>(chrono::steady_clock::now() - debut).count();
}

/**
 * Design pattern strategie : tous les algorithmes ont la meme interface.
 * Design pattern template method : execute() chronometre et verifie, chaque algorithme ecrit seulement resout().
 * */
template <class S, class T>
class AlgoCouverture
{
public:
    virtual ~AlgoCouverture() = default;

    vector<Sommet<T> *> execute(const Graphe<S,T> & graphe, Mesures & mesures) const
    {
        mesures = Mesures();
        const auto debut = chrono::steady_clock::now();
        const vector<Sommet<T> *> couverture = resout(graphe, mesures);
        mesures.temps = secondesDepuis(debut);

        verifie(graphe, couverture); // pas compte dans le temps
        return couverture;
    }

    vector<Sommet<T> *> calcule(const Graphe<S,T> & graphe) const
    {
        Mesures mesures;
        return execute(graphe, mesures);
    }

    /** lance une Erreur si la couverture n'est pas correcte */
    static void verifie(const Graphe<S,T> & graphe, const vector<Sommet<T> *> & couverture)
    {
        ExpertArete<S,T> arete;
        ExpertSommet<S,T> sommet(&arete);
        ExpertDoublon<S,T> doublon(&sommet);
        doublon.verifie(graphe, couverture);
    }

protected:
    virtual vector<Sommet<T> *> resout(const Graphe<S,T> & graphe, Mesures & mesures) const = 0;
};

#endif
