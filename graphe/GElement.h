//
// Created by kaced on 28/12/2026.
//
/*
 * GElement.h
 *
 * Classe de base des sommets, des arêtes et des faces d'un graphe
 *
 *  Created on: 28 juil. 2012
 *      Author: Dominique
 */

#ifndef GELEMENT_H_
#define GELEMENT_H_

#include <AElement.h>

template <class T>
class GElement : public AElement
{
public:

    T info; // information notée dans cet élément

    GElement(const int clef, const T & info) : AElement(clef), info(info) {}

    virtual operator string() const
    {
        ostringstream o;

        o << this->AElement::operator string() << "\n";
        o << "info = \n" << this->info;

        return o.str();
    }

};

#endif /* GELEMENT_H_ */
