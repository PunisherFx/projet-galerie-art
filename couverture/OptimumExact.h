#ifndef OPTIMUMEXACT_H
#define OPTIMUMEXACT_H

#include <AlgoCouverture.h>
#include <GloutonDegreMax.h>
#include <map>
#include <set>

/**
 * Optimum exact, par separation et evaluation (branch and bound). Seulement pour les petits graphes.
 *
 * On choisit un sommet v de degre maximum : soit on prend v, soit on prend tous ses voisins.
 * On abandonne quand on ne peut plus faire mieux que la meilleure couverture connue.
 * */
template <class S, class T>
class OptimumExact : public AlgoCouverture<S,T>
{
    typedef map<int, set<int>> Voisins; // clef d'un sommet restant -> clefs de ses voisins restants

protected:
    vector<Sommet<T> *> resout(const Graphe<S,T> & graphe, Mesures & mesures) const override
    {
        Voisins voisins;
        for (auto * a : graphe.aretes())
        {
            voisins[a->debut()->clef].insert(a->fin()->clef);
            voisins[a->fin()->clef].insert(a->debut()->clef);
        }

        set<int> meilleure; // on part de la couverture du glouton
        for (auto * s : GloutonDegreMax<S,T>().calcule(graphe)) meilleure.insert(s->clef);

        explore(voisins, {}, meilleure);

        vector<Sommet<T> *> couverture;
        for (int clef : meilleure) couverture.push_back(graphe.getSommetParClef(clef));
        mesures.borneInferieure = couverture.size();
        return couverture;
    }

private:
    /** ajoute les sommets de nouveaux a la couverture choisis, les retire du graphe, puis continue la recherche */
    static void prend(const set<int> & nouveaux, Voisins voisins, set<int> choisis, set<int> & meilleure)
    {
        for (int v : nouveaux)
        {
            choisis.insert(v);
            for (int u : voisins[v]) voisins[u].erase(v);
            voisins.erase(v);
        }
        explore(voisins, choisis, meilleure);
    }

    static void explore(const Voisins & voisins, const set<int> & choisis, set<int> & meilleure)
    {
        int v = 0;               // un sommet de degre maximum
        size_t degre = 0;
        size_t sommeDegres = 0;  // 2 fois le nombre d'aretes restantes
        for (const auto & element : voisins)
        {
            sommeDegres += element.second.size();
            if (element.second.size() > degre)
            {
                v = element.first;
                degre = element.second.size();
            }
        }

        if (degre == 0) // plus aucune arete a couvrir
        {
            if (choisis.size() < meilleure.size()) meilleure = choisis;
            return;
        }

        // un sommet couvre au plus degre aretes : il en faut encore au moins aretes / degre (arrondi au dessus)
        const size_t encore = (sommeDegres / 2 + degre - 1) / degre;
        if (choisis.size() + encore >= meilleure.size()) return;

        prend({v}, voisins, choisis, meilleure);
        prend(voisins.at(v), voisins, choisis, meilleure);
    }
};

#endif
