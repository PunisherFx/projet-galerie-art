/*
 * Arc.h
 *
 * représente un arc orienté s'appuyant sur une arête non orientée
 *
 *  Created on: 7 août 2012
 *      Author: Dominique
 */

#ifndef ARC_H_
#define ARC_H_

#include <Arete.h>

template <class S, class T>
class Arc
{
public:
Arete<S,T> * arete;
bool orientation; // true si l'arc a le même sens que l'arête, false sinon

private:
void efface() { if (arete) arete->occ--; }

void initialise(Arete<S,T> * arete, const bool orientation)
{
this->arete = arete;
this->orientation = orientation;
if (arete) arete->occ++;
}

public:

Arc() : arete(NULL), orientation(true) {}

Arc(Arete<S,T> * arete, bool orientation) { initialise(arete, orientation); }

Arc(const Arc<S,T> & arc) : Arc(arc.arete, arc.orientation) {}

~Arc() { efface(); }

const Arc<S,T> & operator = (const Arc<S,T> & arc)
{
efface();
initialise(arc.arete, arc.orientation);
return *this;
}

Sommet<T> * debut() const { return arete->extremites[orientation ? 0 : 1]; }

Sommet<T> * fin() const { return arete->extremites[orientation ? 1 : 0]; }

operator string() const
{
ostringstream s;

s << "Arc = \n";
if (arete) s << "clef Arete = " << arete->clef << "\n";
else s << "clef Arete = NULL\n";
s << "orientation = " << orientation;

return s.str();
}

};

template <class S, class T>
ostream & operator << (ostream & os, const Arc<S,T> & arc) { return os << (string)arc; }

#endif /* ARC_H_ */
