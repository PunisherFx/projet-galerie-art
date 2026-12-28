//
// Created by kaced on 28/12/2026.
//

/*
 * AElement.h
 *
 * Ancêtre de GElement.
 *  Created on: 14 août 2012
 *      Author: Dominique
 */

#ifndef AELEMENT_H_
#define AELEMENT_H_

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

class AElement
{
public:

    int occ;  // nombre d'objets de niveau supérieur s'appuyant sur cet élément (arcs ou arêtes)
    int clef; // identifiant unique de cet élément

    AElement(const int clef) : occ(0), clef(clef) {}

    virtual ~AElement() {}

    /** un élément est isolé si aucun autre ne s'appuie dessus */
    bool estIsole() const { return occ == 0; }

    virtual operator string() const
    {
        ostringstream s;

        s << "occ = " << this->occ << endl;
        s << "clef = " << this->clef;

        return s.str();
    }

};

inline ostream & operator << (ostream & os, const AElement & a) { return os << (string)a; }

inline ostream & operator << (ostream & os, const AElement * a) { return os << (a ? (string)(*a) : "NULL"); }

#endif /* AELEMENT_H_ */
