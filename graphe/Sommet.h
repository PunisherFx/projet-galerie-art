//
// Created by kaced on 28/12/2026.
//
/*
* Sommet.h
*
* représente un sommet dans un graphe
*
*  Created on: 29 juil. 2012
*      Author: Dominique
*/

#ifndef SOMMET_H_
#define SOMMET_H_

#include <GElement.h>

template <class T>
class Sommet : public GElement<T>
{
public:

    /** un sommet est toujours créé isolé */
    Sommet(const int clef, const T & info) : GElement<T>(clef, info) {}

    virtual operator string() const { return "sommet : \n" + this->GElement<T>::operator string(); }

    /**
     * dessine *this sur la fenêtre (version template du design pattern visiteur)
     * retourne true en cas de succès
     * */
    template <class FENETRE>
    bool dessine(FENETRE & fenetre) const { return fenetre.dessine(this); }

};

#endif /* SOMMET_H_ */
