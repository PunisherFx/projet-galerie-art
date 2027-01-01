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
 Face(int clef, const R& info, Arete<S,T>* aretes[3])
     : GElement<R>(clef, info)
 {
  bool utilise[3] = {false, false, false};

  contour[0] = Arc<S,T>(aretes[0], true);
  utilise[0] = true;

  Sommet<T>* sommet = contour[0].fin();

  for (int i = 1; i < 3; i++)
  {
   int k = -1;

   for (int j = 0; j < 3; j++)
   {
    if (!utilise[j] && aretes[j]->contient(sommet))
    {
     k = j;
     break;
    }
   }

   bool orientation = (aretes[k]->debut() == sommet);

   contour[i] = Arc<S,T>(aretes[k], orientation);

   utilise[k] = true;
   sommet = contour[i].fin();
  }
 }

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
s << "nombre d'arcs = ";
//s << tailleCirculaire(this->contour) << "\n";
//s << toStringCirculaire(this->contour,"","\n","");

return s.str();
}

#endif /* FACE_H_ */