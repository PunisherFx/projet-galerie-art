/*
 * Vecteur2D.h
 *
 *  Created on: 21 oct. 2025
 *      Author: Dom
 */

#ifndef OUTILS_VECTEUR2D_H_
#define OUTILS_VECTEUR2D_H_

#include <cmath>
#include <sstream>
#include <iostream>
#include <functional>
#include <MesMaths.h>
#include <Operateurs.h>

using namespace std;

/*
 * creePolaire

+binaire
- unaire
-binaire
Vecteur*réel
réel*Vecteur
rotationQuartDeTourDirect
produit scalaire *
déterminant
norme
angleOrienté
operator string
produit au sens des nombres complexes
operator <<*/

class Vecteur2D
{
public:
double x,y;

/**
 * 1. : ordre pédagogique
 * */
explicit Vecteur2D( const double & x = 0, const double & y = 0) : x(x), y(y) {}

/**
 * 9.
 * */
static const Vecteur2D creePolaire(const double & angle) { return Vecteur2D( cos(angle), sin(angle)); }

/**
 * 3. : ordre pédagogique
 * */
const Vecteur2D operator + ( const Vecteur2D & v) const { return Vecteur2D ( x+v.x, y+v.y); }

/**
 * 15.
 *
 * */
const Vecteur2D & operator +=(const Vecteur2D & v) { x +=v.x; y += v.y; return *this; }

/**
 * 4.
 * */
const Vecteur2D operator - () const { return Vecteur2D( -x, -y); }


/**
 * calcul du symétrique par rapport à l'axe des y (vertical)
 *
 * 19.
 *
 * */
const Vecteur2D ybar() const { return Vecteur2D(-x,y);}

static const Vecteur2D ybar(const Vecteur2D & v) { return v.ybar(); }

/**
 * 6.
 * */
const Vecteur2D operator * (const double & a) const { return Vecteur2D ( a*x, a*y); }

/**
 * 13.
 *
 * déjà fait dans Operateurs.h
 * */
//const Vecteur2D operator / (const double & a) const { return *this * (1/a); }


/**
 * 17.
 * */
const Vecteur2D rotationDirecteQuartDeTour() const
{
return Vecteur2D(-y,x);
}

/**
 * 9.
 *
 * */
double operator *( const Vecteur2D & v) const { return x*v.x + y*v.y; }

/**
 * 16.
 * */
const Vecteur2D & operator *= (const double & a) { x*=a; y *=a; return *this; }


/**
 * 10.
 *
 * */
double norme2() const { return *this * *this; }

/**
 * 11.
 *
 * */
double norme() const { return sqrt(this->norme2()); }

/**
 * 12.
 * */
static double det( const Vecteur2D & v1, const Vecteur2D & v2) { return v1.x*v2.y - v1.y*v2.x; }

/**
 * 14.
 * */
static double angleOriente( const Vecteur2D & v1, const Vecteur2D & v2)
{
double n1 = v1.norme();
double n2 = v2.norme();
Vecteur2D u1 = v1/n1;
Vecteur2D u2 = v2/n2;
double cosv1v2 = u1*u2;
double sinv1v2 = det(u1,u2);
return atan2(sinv1v2,cosv1v2);
}

/*
 * 2. : ordre pédagogique
 * */
operator string () const
{
ostringstream o;
o <<"( " << x <<", " << y <<") ";
return o.str();
}

/**
 * TACHE : construit pseudo-aléatoirement un vecteur r tel que |r-v| <= EPS
 * DONNEES :mappingProba : fct quelconque définie sur [0,1] et à valeurs dans [0,1], autrement dit : [0,1] ---> [0,1]
 * mappingProba sert à modifier la loi de proba de la perturbation aléatoire.
 * par défaut, la perturbation suit la loi de proba uniforme.
 * pour mappinProba, on pourrait aussi prendre x |---> x^2 ou encore x |--->sqrt(x)
 *
 * RESULTATS :
 * 				rayon tel que rayon = |r-v|. rayon a une valeur pseudo-aléatoire
 * 				r par return
 *
 * Suppose qu'un appel à srand() a été fait au préalable
 *
 * */
static const Vecteur2D perturbe (const Vecteur2D & v, const double & EPS, double & rayon,
								 const function<double (const double & x)> &mappingProba = OperationsBase::identite<double>)
{
double x = MesMaths::random();	// on obtient 0 <= x <= 1	avec la loi uniforme
x = mappingProba(x);			// on a encore 0 <= x <= 1  avec la loi définié par mappingProba
rayon = x*EPS;	// 0 <= rayon <= EPS
double alfa = MesMaths::random()*MesMaths::DEUXPI;	// 0 <= alfa <= 2PI
return v + Vecteur2D::creePolaire(alfa)*rayon;
}

/**
 * 18.
 *
 * */
static const Vecteur2D rendUnitaire( const Vecteur2D & v) { return v/v.norme(); }


/** produit au sens des nombres complexes.
 * expliquer comment cela représente une rotation
 * multiplier par un nombre complexe unitaire */
const Vecteur2D operator ^(const Vecteur2D & v) const
{
return Vecteur2D(x*v.x - y*v.y, x*v.y + y*v.x);
}

/** on suppose que xMin <= xMax à l'appel
 * met à jour l'intervalle [xMin,xMax] grâce à a
 *
 * 20.
 * */
static void englobant(const Vecteur2D & a, Vecteur2D & coinBG, Vecteur2D & coinHD)
{
MesMaths::englobant(a.x,coinBG.x,coinHD.x);
MesMaths::englobant(a.y,coinBG.y,coinHD.y);
}


};

/**
 * 5.
 * */
inline const Vecteur2D operator - ( const Vecteur2D & v1, const Vecteur2D & v2) { return v1 + -v2; }

/**
 * 7.
 * */
inline const Vecteur2D operator *( const double & a, const Vecteur2D & v) { return v*a; }

/**
 * 8.
 * */
inline ostream & operator << ( ostream & o, const Vecteur2D & v) { return o << (string) v; }

/**
* lit sur is une chaîne de la forme ( nombre1 format double , nombre2 format double )
* et construit puis renvoie v(nombre1,nombre2)
* // les espaces sont nécessaires après ( et , et )
* 21. 
*/
inline istream & operator >> ( istream & is, Vecteur2D & v )
{

string parentheseOuvrante, parentheseFermante, virgule;
double x,y;
is >> parentheseOuvrante >> x >> virgule >> y >> parentheseFermante;
v = Vecteur2D(x,y);
return is;
// il reste à vérifier la valeur de parentheseOuvrante, parentheseFermante et virgule
// et le cas échéant lancer une exception
}

/**
 * utilisé dans la version 3 de vague
 *
 * */
class OperateurAffine
{
public:
double lambda;
Vecteur2D trans;

OperateurAffine( const double & lambda, const Vecteur2D & trans): lambda(lambda),trans(trans) {}

const Vecteur2D operator()( const Vecteur2D & v) const { return lambda*v + trans; }

};

#endif /* OUTILS_VECTEUR2D_H_ */