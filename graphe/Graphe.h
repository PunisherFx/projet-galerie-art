//
// Created by kaced on 28/12/2026.
//
/*
 * Graphe.h
 *
 * Graphe classique (arêtes, sommets).
 * Une arête transporte une info de type S, un sommet transporte une info de type T
 *
 *  Created on: 30 juil. 2012
 *      Author: Dominique
 */

#ifndef GRAPHE_H_
#define GRAPHE_H_

#include <vector>
#include <algorithm>
#include <PElement.h>
#include <Erreur.h>
#include <Lecture.h>
#include <Sommet.h>
#include <Arete.h>
#include <functional>
//-------------------------------------------------------------------------------------------
// Outils communs à Graphe<S,T> et BRep<R,S,T>. GELEMENT = Sommet<T>, Arete<S,T> ou Face<R,S,T>
//-------------------------------------------------------------------------------------------

/** dessine tous les éléments de la liste. Retourne true si tous ont été dessinés */
template <class GELEMENT, class FENETRE>
bool dessineListe(const PElement<GELEMENT> * liste, FENETRE & fenetre)
{
bool ok = true;
for (; liste; liste = liste->s) ok = liste->v->dessine(fenetre) && ok;
return ok;
}

template <class GELEMENT>
const string toStringGElements(const PElement<GELEMENT> * liste)
{
return liste ? PElement<GELEMENT>::toString(liste, "", "\n", "\n") : "";
}

/** cherche l'élément de clef donnée, NULL s'il n'existe pas */
template <class GELEMENT>
GELEMENT * getParClef(const PElement<GELEMENT> * liste, const int clef)
{
return PElement<GELEMENT>::cherche(liste, [clef](const GELEMENT * e) { return e->clef == clef; });
}

/** efface un élément isolé de la liste (cf. Graphe::effaceSommetIsole). En sortie : element == NULL */
template <class GELEMENT>
void effaceIsole(GELEMENT * & element, PElement<GELEMENT> * & liste)
{
Erreur::lanceSi(!element, "effacement d'un élément NULL");
Erreur::lanceSi(!element->estIsole(), "effacement d'un élément non isolé");
Erreur::lanceSi(!PElement<GELEMENT>::retire(element, liste), "l'élément à effacer n'est pas dans le graphe");
delete element;
element = NULL;
}

template <class GELEMENT>
void effaceTousIsoles(PElement<GELEMENT> * & liste)
{
PElement<GELEMENT>::efface3([](const GELEMENT * e) { return e->estIsole(); }, liste);
}

//-------------------------------------------------------------------------------------------

template <class S, class T>
class Graphe
{
protected:
int prochaineClef; // l'identifiant du prochain élément ajouté

/** réserve une clef imposée (lecture dans un fichier, copie) */
int reserveClef(const int clef) { prochaineClef = max(clef + 1, prochaineClef); return clef; }

void initAVide() { prochaineClef = 0; lSommets = NULL; lAretes = NULL; }

/** les arêtes d'abord : leur destructeur modifie les sommets */
void efface() { PElement<Arete<S,T>>::efface2(lAretes); PElement<Sommet<T>>::efface2(lSommets); initAVide(); }

/** ajoute à *this une copie de graphe, avec les mêmes clefs. *this doit être vide */
void copie(const Graphe<S,T> & graphe)
{
for (const Sommet<T> * s : graphe.sommets()) creeSommet(s->info, s->clef);
for (const Arete<S,T> * a : graphe.aretes())
  creeArete(a->info, getSommetParClef(a->debut()->clef), getSommetParClef(a->fin()->clef), a->clef);
prochaineClef = graphe.prochaineClef;
}

void vole(Graphe<S,T> & graphe)
{
prochaineClef = graphe.prochaineClef; lSommets = graphe.lSommets; lAretes = graphe.lAretes;
graphe.initAVide();
}

public:
PElement<Arete<S,T>> * lAretes;
PElement<Sommet<T>> * lSommets;

Graphe() { initAVide(); }

Graphe(const Graphe<S,T> & graphe) { initAVide(); copie(graphe); }

Graphe(Graphe<S,T> && graphe) { vole(graphe); }

const Graphe<S,T> & operator = (const Graphe<S,T> & graphe)
{
if (this != &graphe) { efface(); copie(graphe); }
return *this;
}

const Graphe<S,T> & operator = (Graphe<S,T> && graphe)
{
if (this != &graphe) { efface(); vole(graphe); }
return *this;
}

virtual ~Graphe() { efface(); }

//--------------------------- consultation ---------------------------------------------------

int nombreSommets() const { return PElement<Sommet<T>>::taille(lSommets); }

int nombreAretes() const { return PElement<Arete<S,T>>::taille(lAretes); }

int getProchaineClef() const { return prochaineClef; }

/**
 * les sommets et les arêtes par ordre de création.
 * Les algorithmes de graphe utilisent ces méthodes : ils ne connaissent pas les listes PElement
 * */
vector<Sommet<T> *> sommets() const { return enVector(lSommets); }

vector<Arete<S,T> *> aretes() const { return enVector(lAretes); }

Sommet<T> * getSommetParClef(const int clef) const { return getParClef(lSommets, clef); }

Arete<S,T> * getAreteParClef(const int clef) const { return getParClef(lAretes, clef); }

/** cherche l'arête s1 - s2 ou s2 - s1, NULL si elle n'existe pas */
Arete<S,T> * getAreteParSommets(const Sommet<T> * s1, const Sommet<T> * s2) const
{
return PElement<Arete<S,T>>::cherche(lAretes, [=](const Arete<S,T> * a) { return a->estEgal(s1, s2); });
}

/** l'appelant doit effacer les maillons de la liste obtenue (PElement::efface1) */
PElement<Arete<S,T>> * aretesAdjacentes(const Sommet<T> * sommet) const
{
return PElement<Arete<S,T>>::filtre(lAretes, [=](const Arete<S,T> * a) { return a->contient(sommet); });
}

/** l'appelant doit effacer les maillons de la liste obtenue (PElement::efface1) */
PElement<Sommet<T>> * voisins(const Sommet<T> * sommet) const
{
PElement<Sommet<T>> * r = NULL;
PElement<Arete<S,T>> * adjacentes = aretesAdjacentes(sommet);
for (PElement<Arete<S,T>> * l = adjacentes; l; l = l->s) r = new PElement<Sommet<T>>(l->v->autreExtremite(sommet), r);
PElement<Arete<S,T>>::efface1(adjacentes);
return r;
}

//--------------------------- modification ---------------------------------------------------

/** crée un sommet isolé */
Sommet<T> * creeSommet(const T & info) { return creeSommet(info, prochaineClef); }

/** crée un sommet isolé avec une clef imposée */
Sommet<T> * creeSommet(const T & info, const int clef)
{
Sommet<T> * s = new Sommet<T>(reserveClef(clef), info);
lSommets = new PElement<Sommet<T>>(s, lSommets);
return s;
}

/** crée une arête joignant debut et fin, met à jour leurs champs occ */
Arete<S,T> * creeArete(const S & info, Sommet<T> * debut, Sommet<T> * fin)
{
return creeArete(info, debut, fin, prochaineClef);
}

/** crée une arête avec une clef imposée */
Arete<S,T> * creeArete(const S & info, Sommet<T> * debut, Sommet<T> * fin, const int clef)
{
Erreur::lanceSi(!debut || !fin, "une arête doit avoir 2 extrémités");
Arete<S,T> * a = new Arete<S,T>(reserveClef(clef), info, debut, fin);
lAretes = new PElement<Arete<S,T>>(a, lAretes);
return a;
}

/** lance une Erreur si l'élément est NULL, n'est pas isolé ou n'appartient pas au graphe. Le met à NULL en sortie */
void effaceSommetIsole(Sommet<T> * & sommet) { effaceIsole(sommet, lSommets); }

void effaceAreteIsolee(Arete<S,T> * & arete) { effaceIsole(arete, lAretes); }

void effaceTousSommetsIsoles() { effaceTousIsoles(lSommets); }

void effaceToutesAretesIsolees() { effaceTousIsoles(lAretes); }

//--------------------------- dessin et écriture ---------------------------------------------

/** cf. Sommet::dessine */
template <class FENETRE>
bool dessine(FENETRE & fenetre) const
{
bool okA = dessineListe(lAretes, fenetre);
bool okS = dessineListe(lSommets, fenetre);
return okA && okS;
}

/** plus petite boîte [min,max] contenant f(s) pour tous les sommets s. Le graphe ne doit pas être vide */
template <class Q, class FONCTEUR>
void minMaxBoite(Q & min, Q & max, const FONCTEUR & f, const function<void(const Q &, Q &, Q &)> & englobant) const
{
PElement<Sommet<T>>::template minMaxBoite<Q,FONCTEUR>(lSommets, min, max, f, englobant);
}

virtual operator string() const
{
ostringstream s;

s << "graphe\n";
s << "prochaine clef = " << prochaineClef << endl;
s << "nombre de sommets = " << nombreSommets() << endl << toStringGElements(lSommets);
s << "nombre d'arêtes = " << nombreAretes() << endl << toStringGElements(lAretes);

return s.str();
}

/** remplace *this par le graphe écrit dans is, au format de operator string */
virtual void lis(istream & is)
{
efface();
int prochaine = lisValeur<int>(is);

for (int n = lisValeur<int>(is); n > 0; n--)
  {
  lisValeur<int>(is); // occ, recalculé par le graphe
  int clef = lisValeur<int>(is);
  creeSommet(lisValeur<T>(is), clef);
  }

for (int n = lisValeur<int>(is); n > 0; n--)
  {
  lisValeur<int>(is);
  int clef = lisValeur<int>(is);
  S info = lisValeur<S>(is);
  Sommet<T> * debut = getSommetParClef(lisValeur<int>(is));
  Sommet<T> * fin = getSommetParClef(lisValeur<int>(is));
  creeArete(info, debut, fin, clef);
  }
prochaineClef = prochaine;

// un nouvel élément est placé en tête de liste, on a donc tout lu à l'envers
PElement<Sommet<T>>::retourne(lSommets);
PElement<Arete<S,T>>::retourne(lAretes);
}

protected:

/** la liste est construite par le début : on la retourne pour avoir l'ordre de création */
template <class GELEMENT>
static vector<GELEMENT *> enVector(const PElement<GELEMENT> * l)
{
vector<GELEMENT *> r;
for (; l; l = l->s) r.push_back(l->v);
reverse(r.begin(), r.end());
return r;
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

template <class S, class T>
ostream & operator << (ostream & os, const Graphe<S,T> & graphe) { return os << (string)graphe; }

template <class S, class T>
istream & operator >> (istream & is, Graphe<S,T> & graphe) { graphe.lis(is); return is; }

#endif /* GRAPHE_H_ */
