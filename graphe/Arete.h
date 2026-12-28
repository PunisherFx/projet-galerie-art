//
// Created by kaced on 28/12/2026.
//

/*
 * Arete.h
 *
 * représente une arête non orientée dans un graphe
 *
 *  Created on: 29 juil. 2012
 *      Author: Dominique
 */

#ifndef ARETE_H_
#define ARETE_H_

#include <Sommet.h>

template <class S, class T>
class Arete : public GElement<S>
{
public:

    Sommet<T> * extremites[2];

    Sommet<T> * debut() const { return extremites[0]; }
    Sommet<T> * fin() const { return extremites[1]; }

    /** une arête est toujours créée isolée, par contre elle s'appuie sur ses 2 extrémités */
    Arete(const int clef, const S & info, Sommet<T> * debut, Sommet<T> * fin) : GElement<S>(clef, info)
    {
        extremites[0] = debut; extremites[1] = fin;
        debut->occ++; fin->occ++;
    }

    ~Arete() { debut()->occ--; fin()->occ--; }

    // dupliquer une arête rendrait le graphe incohérent
    Arete(const Arete<S,T> &) = delete;
    const Arete<S,T> & operator = (const Arete<S,T> &) = delete;

    /** HYPOTHESE : s est une des 2 extrémités de *this */
    Sommet<T> * autreExtremite(const Sommet<T> * s) const { return s == debut() ? fin() : debut(); }

    /** vérifie si s est une des 2 extrémités de *this */
    bool contient(const Sommet<T> * s) const { return s == debut() || s == fin(); }

    /** vérifie si *this s'appuie sur s1 et s2, dans n'importe quel ordre */
    bool estEgal(const Sommet<T> * s1, const Sommet<T> * s2) const
    {
        return (s1 == debut() && s2 == fin()) || (s1 == fin() && s2 == debut());
    }

    virtual operator string() const
    {
        ostringstream o;

        o << "arête : \n" << this->GElement<S>::operator string() << "\n";
        o << "clef debut = " << debut()->clef << "\n";
        o << "clef fin = " << fin()->clef;

        return o.str();
    }

    /** cf. Sommet::dessine */
    template <class FENETRE>
    bool dessine(FENETRE & fenetre) const { return fenetre.dessine(this); }

};

#endif /* ARETE_H_ */
