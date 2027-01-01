/*
 * Face.h
 *
 * représente une face plane orientée d'un Brep.
 Elle est munie d'un coté au dessus et d'un coté au dessous
 *
 * Elle est délimitée par une liste circulaire orientée d'arcs qui
  définit le dessus et le dessous.
  La normale définie par le contour est sortante.
 * c-à-d qu'elle indique le dessus
 *
 * Elle est munie d'une information R en plus des informations S des arêtes
 * et des informations T des sommets
 *
  */

#ifndef FACE_H_
#define FACE_H_

#include <iostream>
#include <string>
#include <GElement.h>
#include <Arete.h>
#include <Arc.h>

template <class R, class S, class T>
class Face : public GElement<R>
{
public:
Arc<S,T> contour[3]; // liste circulaire orientée d'arcs orientés

/**
crée une face à partir des 3 arêtes qui forment son contour
On suppose que les 3 arêtes du tableau aretes forment un triangle
le sens de this est défini par le tableau arêtes

Les arêtes sont modifiées (champ occ mis à jour)
*/
Face(const int clef, const R & info, Arete<S,T> * aretes[3]) : GElement<R>(clef, info)
{
    // l'arc i finit sur le sommet commun aux arêtes i et i+1
    for (int i = 0; i < 3; i++)
        contour[i] = Arc<S,T>(aretes[i], aretes[(i + 1) % 3]->contient(aretes[i]->fin()));
}

/** le sommet numéro i de la face, i = 0, 1 ou 2 */
Sommet<T> * sommet(const int i) const { return contour[i].debut(); }

/** vérifie si arete est un des côtés de la face */
bool contient(const Arete<S,T> * arete) const
{
    return arete == contour[0].arete || arete == contour[1].arete || arete == contour[2].arete;
}

/** vérifie si s est un des sommets de la face */
bool contient(const Sommet<T> * s) const { return s == sommet(0) || s == sommet(1) || s == sommet(2); }

virtual operator string () const;

//--------------------------------------------------------------------------------------------------------

/**
 * TACHE : dessine la face *this sur la fenêtre
 *
 * RESULTATS : fenêtre (modifiée) et
 *             par return, un booléen indiquant si la face a été dessinée avec succès.
 *             Si retourne true alors la face a été dessinée
 *             Si retourne false alors la face n'a pas été dessinée
 *
 * */
template <class FENETRE>
bool dessine(FENETRE & fenetre) const { return fenetre.dessine(this); }

//------------------------ Face ------------------------------
};

template <class R, class S, class T>
ostream & operator << (ostream & os, const Face<R,S,T> & face)
{
return os << (string) face;
}

template <class R, class S, class T>
Face<R,S,T>::operator string () const
{
ostringstream s;

s << "face = \n";
s << this->GElement<R>::operator string() << "\n";
s << "nombre d'arcs = 3";
for (const Arc<S,T> & arc : contour) s << "\n" << arc;

return s.str();
}

#endif /* FACE_H_ */
