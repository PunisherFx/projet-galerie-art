#ifndef EXPERTCOR_H
#define EXPERTCOR_H

#include <Erreur.h>
#include <Graphe.h>
#include <unordered_set>

/** Design pattern chaine de responsabilite : chaque expert controle une chose, puis passe au suivant */
template <class S, class T>
class ExpertCOR
{
    const ExpertCOR * suivant;

    virtual void controle(const Graphe<S,T> & graphe, const unordered_set<Sommet<T> *> & choisis,
                          size_t taille) const = 0;

public:
    explicit ExpertCOR(const ExpertCOR * suivant = nullptr) : suivant(suivant) {}
    virtual ~ExpertCOR() = default;

    void verifie(const Graphe<S,T> & graphe, const vector<Sommet<T> *> & couverture) const
    {
        unordered_set<Sommet<T> *> choisis(couverture.begin(), couverture.end());
        // La premiere erreur arrete la chaine.
        for (auto * expert = this; expert; expert = expert->suivant)
            expert->controle(graphe, choisis, couverture.size());
    }
};

template <class S, class T>
class ExpertDoublon : public ExpertCOR<S,T>
{
public:
    using ExpertCOR<S,T>::ExpertCOR;

private:
    void controle(const Graphe<S,T> &, const unordered_set<Sommet<T> *> & choisis,
                  size_t taille) const override
    {
        Erreur::lanceSi(choisis.size() != taille, "sommet en double dans la couverture");
    }
};

template <class S, class T>
class ExpertSommet : public ExpertCOR<S,T>
{
public:
    using ExpertCOR<S,T>::ExpertCOR;

private:
    void controle(const Graphe<S,T> & graphe, const unordered_set<Sommet<T> *> & choisis,
                  size_t) const override
    {
        size_t presents = 0;
        for (auto * s : graphe.sommets()) presents += choisis.count(s);
        Erreur::lanceSi(presents != choisis.size(), "sommet absent du graphe");
    }
};

template <class S, class T>
class ExpertArete : public ExpertCOR<S,T>
{
public:
    using ExpertCOR<S,T>::ExpertCOR;

private:
    void controle(const Graphe<S,T> & graphe, const unordered_set<Sommet<T> *> & choisis,
                  size_t) const override
    {
        for (auto * a : graphe.aretes())
            Erreur::lanceSi(!choisis.count(a->debut()) && !choisis.count(a->fin()), "arete non couverte");
    }
};

#endif
