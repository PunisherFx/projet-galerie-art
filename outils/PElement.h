//
// Created by kaced on 28/12/2026.
//
/**
 *Maillon d'une liste chainée génerique : v = la valeur(un pointeur) s = le suivant
 *le but c'est de ranger les sommets , les arretes et les faces du graphe
 */

#ifndef PELEMENT_H
#define PELEMENT_H
#include <string>
#include <cstddef>
#include <sstream>


using namespace std ;
template <class T>

class PElement {
public :
 T * v;
 PElement<T> *s;

 PElement(T * v , PElement<T> *s) : v(v), s(s) {}

 static int taille(const PElement<T> *l) {
  int n = 0;
  while (l != NULL)
  {
   n++;
   l = l->s;
  }
  return n;
 }

 static const string toString(const PElement<T> * l, const string & debut,const string & separateur, const string & fin)
 {
  ostringstream o;
  o << debut;
  while (l != NULL)
  {
   o << *(l->v);
   if (l->s != NULL) o << separateur;
   l = l->s;
  }
  o << fin;
  return o.str();
 }

 static bool appartient(const T * a, const PElement<T> * l) {
  while (l != NULL)
  {
   if (l->v == a) return true;
   l = l->s;
  }
  return false;
 }

 static bool retire(const T * a, PElement<T> * & l)
 {
  PElement<T> * precedent = NULL;
  PElement<T> * courant = l;

  while (courant != NULL && courant->v != a)
  {
   precedent = courant;
   courant = courant->s;
  }

  if (courant == NULL) return false;           // pas trouvé

  if (precedent == NULL) l = courant->s;       // c'était le premier
  else precedent->s = courant->s;              // on saute le maillon

  delete courant;
  return true;
 }

 // détruit les maillons, mais garde les valeurs
 static void efface1(PElement<T> * & l)
 {
  while (l != NULL)
  {
   PElement<T> * suivant = l->s; // à garder avant le delete
   delete l;
   l = suivant;
  }
 }

 // détruit les maillons ET les valeurs
 static void efface2(PElement<T> * & l)
 {
  while (l != NULL)
  {
   PElement<T> * suivant = l->s;
   delete l->v;
   delete l;
   l = suivant;
  }
 }

};



#endif //PELEMENT_H
