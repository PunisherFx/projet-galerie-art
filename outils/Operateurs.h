/*
 * Operateurs.h
 *
 *  Created on: 30 oct. 2025
 *      Author: Dom
 */

#ifndef OUTILS_OPERATEURS_H_
#define OUTILS_OPERATEURS_H_


class OperateurAffine1
{
public:
double lambda, trans;

OperateurAffine1( const double & lambda, const double & trans):lambda(lambda),trans(trans) {}

double operator ()( const double & x) const { return lambda*x + trans; }
};

template <class T>
const T operator / (const T & v, const double & a) { return v*(1/a); }

template <class T>
const T & operator /= (T & v, const double & a) { return v*=(1/a); }

//-----------------------------------------------------------------------------------------------------

class OperationsBase
{
public:

template <class T>
static const T identite( const T & a) { return a; }

};


#endif /* OUTILS_OPERATEURS_H_ */
