/*
 * BRep.h
 *
 * représente un graphe contenant sommets, arêtes et faces planes. Permet de modéliser une scène constituée de surfaces polyédriques
 *
 * Une face transporte une info de type R
 * Une arête transporte une info de type S
 * Un sommet transporte une info de type T
 *
 * Les faces sont orientées. Elles possèdent un coté dessus et un coté au dessous
 *
 */

#ifndef BREP_H_
#define BREP_H_


#include <iostream>
#include <string>
#include <PElement.h>
#include <Erreur.h>
#include <GElement.h>
#include <Sommet.h>
#include <Arete.h>
#include <Arc.h>
#include <Graphe.h>
#include "Face.h"

using namespace std;

template <class R, class S, class T>
class BRep : public Graphe<S,T>
{
public:
PElement<Face<R,S,T> > *lFaces; /* liste récursive de faces */

/** crée un BRep vide*/
BRep();

//--------------------------------------------------------------------------------------------------------------------------

/**
 * crée une face isolée à partir des 3 arêtes qui forment son contour
 * On suppose que les 3 arêtes du tableau bord forment un triangle
 * le sens de la face est défini par le tableau bord
 *
 * Les arêtes sont modifiées (champ occ mis à jour)
 *
 *  Gère prochaineClef
 *
 * */

inline Face<R,S,T> * creeFace( const R & info, Arete<S,T> * (bord[3]))
{
Face<R,S,T> * face = new Face<R,S,T>( this->prochaineClef++, info, bord);

lFaces = new PElement<Face<R,S,T> >(face,lFaces);

return face;
}

/**
 * Efface une face
 * Lance une Erreur si :
 * 1) face == NULL à l'appel
 * ou si
 * 2) face n'est pas isolée
 * ou si
 * 3) face n'appartient pas au BRep
 *
 * En sortie : face == NULL
 *
 * modifie le BRep (*this)
 *
 *  met à jour les champs occ des arêtes sur lesquelles s'appuie face
 *
 * DONNEES : *this, face
 * RESULTATS : *this, face
 *
 *
 * */

void effaceFace( Face<R,S,T> * & face);

/**
 * efface toute face vérifiant condition
 *
 * */
//void effaceToutesFacesParCondition( const Condition <Face<R,S,T> > * condition) {PElement<Face<R,S,T>>::efface3(condition,lFaces);}
 template <class CONDITION>
 void effaceToutesFacesParCondition(const CONDITION& condition)
 {
  PElement<Face<R,S,T>>::efface3(condition, lFaces);
 }
/**
 * Efface une arête en cascade (au sens des BDs)
 * c-à-d efface d'abord toutes les éventuelles faces qui s'appuient sur arete pui efface arete en tant qu'arête isolée
 *
 * */

void effaceAreteCascade( Arete<S,T> * & arete);

//----------------------------------------------------------------------------------------------

/**
 * Efface un sommet en cascade (au sens des BDs)
 * c-à-d efface d'abord toutes les éventuelles faces et arêtes qui s'appuient sur sommet pui efface sommet en tant que sommet isolé
 *
 * */

void effaceSommetCascade( Sommet<T> * & sommet);

int nombreFaces() const;

PElement< Face<R,S,T> > *  facesAdjacentes(const Arete<S,T> * arete) const;
PElement< Face<R,S,T> > *  facesAdjacentes(const Sommet<T> * sommet) const;
PElement< Face<R,S,T> > *  facesAdjacentes(const Face<R,S,T> * face) const;


/**
 * renvoie un pointeur sur la face dont la clef est "clef"
 *
 * renvoie NULL en cas d'échec
 *
 * */
inline Face<R,S,T>  * getFaceParClef(const int clef) const;



//-----------------------------------------------------------------------------------------------

/**
 * TACHE : construit puis retourne la liste de toutes les faces vérifiant la condition
 *
 * DONNEES : *this, condition
 *
 * HYPOTHESES :
 *             la signature de condition doit être est :
 *
 *                              bool operator()(const Face<R,S,T> * face) const
 *
 *
 * RESULTATS : la liste de toutes les faces de *this vérifiant condition
 *
 *
 * */
template <class CONDITION>
PElement<Face<R,S,T>> * getToutesFacesParCondition( const CONDITION & condition) const
{
return PElement<Face<R,S,T>>::filtre(lFaces, condition);
}

//-----------------------------------------------------------------------------------------------------

/**
 * retourne la 1ère face f rencontrée dans graphe vérifiant la condition
 * pour les détails sur CONDITION condition, cf. méthode précédente
 * retourne NULL si f n'existe pas
 * */
template <class CONDITION>
Face<R,S,T> * getFirstFaceParCondition( const CONDITION & condition) const
{
return PElement<Face<R,S,T>>::cherche(lFaces, condition);
}


//----------------------------------------------------------------------------------------------------------

operator string() const;

//--------------------------------------------------------------------------------------------------------

/**
 * TACHE : dessine le BRep *this sur la fenêtre
 *
 *RESULTATS : fenêtre (modifiée) et
 *            par return, un booléen indiquant si le BRep a été dessiné avec succès.
 *            Si retourne true alors le BRep a été dessiné
 *            Si retourne false alors le BRep n'a pas été dessiné
 * */
template <class FENETRE>
bool dessine(FENETRE & fenetre) const
{
bool okF = dessineListe<Face<R,S,T>,FENETRE>(this->lFaces,fenetre);

bool okG = this->Graphe<S,T>::dessine(fenetre);

return okF && okG;
}

//-----------------------------------------------------------------------------------------------

/**
 * pour un brep :
 * On a toujours f + s -a = c en ne comptant pas la face extérieure non bornée
 * où
 * f : nombre de faces (face extérieure non comptée)
 * s : nombre de sommets
 * a : nombre d'arêtes
 * c : nombre de composantes connexes
 * DONNEES : *this
 * RESULTATS :nombreFaces, nombreAretes, nombreSommets
 * et par return f + s -a (si le graphe est connexe, on doit renvoyer 1)
 *
 * */
int conformiteEuler(int & nombreFaces, int & nombreAretes, int & nombreSommets) const
{
nombreFaces = PElement<Face<R,S,T>>::taille(this->lFaces);
nombreAretes = PElement<Arete<S,T>>::taille(this->lAretes);
nombreSommets = PElement<Sommet<T>>::taille(this->lSommets);

return nombreFaces + nombreSommets - nombreAretes;
}

 ~BRep() {
 PElement<Face<R,S,T>>::efface2(lFaces);
}

 BRep(const BRep&) = delete;
 BRep& operator=(const BRep&) = delete;

//-------------------- BRep -----------------------------
};

template <class R, class S, class T>
ostream & operator << (ostream & os, const BRep<R,S,T> & brep)
{
return os << (string)brep;
}

template <class R, class S, class T>
BRep<R,S,T>::BRep():Graphe<S,T>(),lFaces(NULL){}


/**
 * Efface une face
 * Lance une Erreur si :
 * 1) face == NULL à l'appel
 * ou si
 * 2) face n'est pas isolée
 * ou si
 * 3) face n'appartient pas au BRep
 *
 * En sortie : face == NULL
 *
 * modifie le BRep (*this)
 *
 *  met à jour les champs occ des arêtes sur lesquelles s'appuie face
 *
 * DONNEES : *this, face
 * RESULTATS : *this, face
 *
 *
 * */
template <class R, class S, class T>
void BRep<R,S,T>::effaceFace( Face<R,S,T> * & face)
{
effaceIsole(face, lFaces);
}


/**
 * Efface une arête en cascade (au sens des BDs)
 * c-à-d efface d'abord toutes les éventuelles faces qui s'appuient sur arete pui efface arete en tant qu'arête isolée
 *
 * */

template <class R, class S, class T>
void BRep<R,S,T> :: effaceAreteCascade( Arete<S,T> * & arete)
{
effaceToutesFacesParCondition([=](const Face<R,S,T> * f) { return f->contient(arete); });
this->effaceAreteIsolee(arete);
}

/**
 * Efface un sommet en cascade (au sens des BDs)
 * c-à-d efface d'abord toutes les éventuelles faces et arêtes qui s'appuient sur sommet pui efface sommet en tant que sommet isolé
 *
 * Cette méthode ressemble bcp à la précédente mais c'est très lourd d'éliminer cette redondance
 *
 * */

template <class R, class S, class T>
void BRep<R,S,T> :: effaceSommetCascade( Sommet<T> * & sommet)
{
effaceToutesFacesParCondition([=](const Face<R,S,T> * f) { return f->contient(sommet); });
PElement<Arete<S,T>>::efface3([=](const Arete<S,T> * a) { return a->contient(sommet); }, this->lAretes);
this->effaceSommetIsole(sommet);
}


// static const PElement< T > * appartient( const T * a, const PElement<T> * l);

template <class R, class S, class T>
int BRep<R,S,T>::nombreFaces() const {return PElement<Face<R,S,T> >::taille(lFaces);}

template <class R, class S, class T>
PElement< Face<R,S,T> > *  BRep<R,S,T>::facesAdjacentes(const Arete<S,T> * arete) const
{
return getToutesFacesParCondition([=](const Face<R,S,T> * f) { return f->contient(arete); });
}

template <class R, class S, class T>
PElement< Face<R,S,T> > *  BRep<R,S,T>::facesAdjacentes(const Sommet<T> * sommet) const
{
return getToutesFacesParCondition([=](const Face<R,S,T> * f) { return f->contient(sommet); });
}

template <class R, class S, class T>
PElement< Face<R,S,T> > *  BRep<R,S,T>::facesAdjacentes(const Face<R,S,T> * face) const
{
// 2 faces sont adjacentes si elles ont une arête en commun
return getToutesFacesParCondition([=](const Face<R,S,T> * f)
    {
    return f != face && (f->contient(face->contour[0].arete) || f->contient(face->contour[1].arete)
                                                             || f->contient(face->contour[2].arete));
    });
}

/**
 * renvoie un pointeur sur la face dont la clef est "clef"
 *
 * renvoie NULL en cas d'échec
 *
 * */

template <class R, class S, class T>
inline Face<R,S,T>  * BRep<R,S,T> :: getFaceParClef(const int clef) const
{
return getParClef(lFaces, clef);
}

//------------------------------------------------------------------------------

template <class R, class S, class T>
BRep<R,S,T>::operator string() const
{
ostringstream s;

s << "Brep\n";
s << this->Graphe<S,T>::operator string();

s << "nombre de faces = ";
s << this->nombreFaces() << endl;
s << toStringGElements<Face<R,S,T>>(this->lFaces);

return s.str();

}

#endif /* BREP_H_ */
