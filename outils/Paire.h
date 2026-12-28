/*
 * AlgebreLineaire.h
 *
 *  Created on: 30 juin 2011
 *      Author: Valérie
 */

#ifndef PAIRE_H_
#define PAIRE_H_

#include <math.h>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;



//----------------------------------------------------------------------------------------------------

/*
 * Définit un couple de valeurs où les 2 valeurs ne sont pas forcément de même nature
 *
 * */
template < class S, class T>
class Paire
{
public:
S x; T y;
//Paire( const S & x = (S)0, const T & y = (T)-1) : x(x), y(y) {}
explicit Paire( const S & x = S(), const T & y = T()) : x(x), y(y) {}

/** valeurs par défaut pour l'opérateur de conversion en string, volontairement non constantes */

static char DEBUT;
static char SEP;
static char FIN;

virtual operator string() const
{
// DEB, SEP et FIN sont des attributs partagés de la classe. Il ont des valeurs par défaut qui peuvent être changées
ostringstream os;
os << DEBUT << ' ' << this->x <<' ' << SEP << ' ' << this->y << ' ' << FIN;
return os.str();
}

friend ostream & operator << ( ostream & o, const Paire<S,T> & paire) {return o << (string) paire; }

//-----------------------------------------------------------------------------------------------------------

bool operator == ( const Paire<S,T> & paire) const { return x == paire.x && y == paire.y; }


//--------------------------------------------------------------------------------------


}; //------------------- Paire <S,T> --------------------------------------

template <class S, class T> /*static*/ char Paire<S,T>::DEBUT = '(';
template <class S, class T> /*static*/ char Paire<S,T>::SEP = ',';
template <class S, class T> /*static*/ char Paire<S,T>::FIN = ')';

//------------------------------------------------------------------------------------------------------




#endif /* PAIRE_H_ */
