/*
 * ExpertDiagonale.h
 *
 * Amelioration locale (paragraphe 5.3 du document de M. Michel) :
 * faut-il remplacer l'arete a-b par l'arete p-c ?
 *
 *           b
 *         / | \
 *        c  |  p
 *         \ | /
 *           a
 *
 * Design pattern chaine de responsabilite : un expert repond s'il sait, sinon il demande au suivant.
 */

#ifndef EXPERTDIAGONALE_H
#define EXPERTDIAGONALE_H

#include <Vecteur2D.h>

/** HYPOTHESE : (p,a,b) n'est pas dans le sens indirect, et c est de l'autre cote de l'arete a-b */
struct Quadrilatere
{
    Vecteur2D p, a, c, b;
};

/** double de l'aire du triangle (a,b,c) : positif dans le sens direct, nul si les 3 points sont alignes */
inline double aire2(const Vecteur2D & a, const Vecteur2D & b, const Vecteur2D & c)
{
    return Vecteur2D::det(b - a, c - a);
}

class ExpertDiagonale
{
public:
    static constexpr double EPS = 1e-9; // en dessous, une aire est consideree comme nulle

    explicit ExpertDiagonale(const ExpertDiagonale * suivant = nullptr) : suivant(suivant) {}
    virtual ~ExpertDiagonale() = default;

    /** retourne true s'il faut remplacer a-b par p-c */
    bool faitEchanger(const Quadrilatere & q) const
    {
        if (saitRepondre(q)) return reponse(q);
        return suivant != nullptr && suivant->faitEchanger(q);
    }

private:
    const ExpertDiagonale * suivant;

    virtual bool saitRepondre(const Quadrilatere & q) const = 0;
    virtual bool reponse(const Quadrilatere & q) const = 0;
};

/** si p-c sort du quadrilatere, elle traverserait un autre triangle : on refuse */
class ExpertPlanaire : public ExpertDiagonale
{
public:
    using ExpertDiagonale::ExpertDiagonale;

private:
    bool saitRepondre(const Quadrilatere & q) const override
    {
        return aire2(q.p, q.a, q.c) <= EPS || aire2(q.p, q.c, q.b) <= EPS;
    }
    bool reponse(const Quadrilatere &) const override { return false; }
};

/** si p est sur l'arete a-b, le triangle (p,a,b) est plat : on accepte pour le supprimer */
class ExpertTrianglePlat : public ExpertDiagonale
{
public:
    using ExpertDiagonale::ExpertDiagonale;

private:
    bool saitRepondre(const Quadrilatere & q) const override { return aire2(q.p, q.a, q.b) <= EPS; }
    bool reponse(const Quadrilatere &) const override { return true; }
};

/** dernier expert, il repond toujours : on garde l'arete la plus courte */
class ExpertLongueur : public ExpertDiagonale
{
public:
    using ExpertDiagonale::ExpertDiagonale;

private:
    bool saitRepondre(const Quadrilatere &) const override { return true; }
    bool reponse(const Quadrilatere & q) const override { return (q.c - q.p).norme2() < (q.b - q.a).norme2(); }
};

#endif //EXPERTDIAGONALE_H
