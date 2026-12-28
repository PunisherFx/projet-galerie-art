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
#include <functional>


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

 /** retourne la premiere valeur de l qui verifie condition, NULL si elle n'existe pas */
 template <class CONDITION>
 static T * cherche(const PElement<T> * l, const CONDITION & condition)
 {
  for (; l != NULL; l = l->s) if (condition(l->v)) return l->v;
  return NULL;
 }

 /** construit la liste des valeurs de l qui verifient condition (les valeurs ne sont pas copiees) */
 template <class CONDITION>
 static PElement<T> * filtre(const PElement<T> * l, const CONDITION & condition)
 {
  PElement<T> * r = NULL;
  for (; l != NULL; l = l->s) if (condition(l->v)) r = new PElement<T>(l->v, r);
  return r;
 }

 /** inverse l'ordre des maillons */
 static void retourne(PElement<T> * & l)
 {
  PElement<T> * r = NULL;
  while (l != NULL)
  {
   PElement<T> * suivant = l->s;
   l->s = r;
   r = l;
   l = suivant;
  }
  l = r;
 }

 /** efface les maillons ET les valeurs qui verifient condition */
 template <class CONDITION>
 static void efface3(const CONDITION & condition, PElement<T> * & l)
 {
  PElement<T> * gardes = NULL;
  while (l != NULL)
  {
   PElement<T> * suivant = l->s;
   if (condition(l->v)) { delete l->v; delete l; }
   else { l->s = gardes; gardes = l; }
   l = suivant;
  }
  retourne(gardes); // pour garder le meme ordre qu'au depart
  l = gardes;
 }

 /** plus petit intervalle [min,max] contenant f(v) pour toutes les valeurs v de l. l ne doit pas etre vide */
 template <class Q, class FONCTEUR>
 static void minMaxBoite(const PElement<T> * l, Q & min, Q & max, const FONCTEUR & f,
                         const function<void(const Q &, Q &, Q &)> & englobant)
 {
  for (min = max = f(l->v); l != NULL; l = l->s) englobant(f(l->v), min, max);
 }

};

#endif //PELEMENT_H
