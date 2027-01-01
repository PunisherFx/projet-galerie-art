//
// Created by 33678 on 29/12/2026.
//

#ifndef GALERIE_NUAGE_H
#define GALERIE_NUAGE_H

#include <string>
#include <vector>
#include <Vecteur2D.h>

/** lit un fichier de points : un contour ou un nuage */
vector<Vecteur2D> lireNuage(const string & nomFichier);

/** 4.1 : garde les points situes a l'interieur du contour */
vector<Vecteur2D> pointsDansContour(const vector<Vecteur2D> & points, const vector<Vecteur2D> & contour);

/** 4.2 : les points du contour puis ceux du nuage, sans doublon */
vector<Vecteur2D> construireN2(const vector<Vecteur2D> & pointsDansContours, const vector<Vecteur2D> & contour);

/** les coins bas gauche et haut droit du plus petit rectangle qui contient tous les points */
void minMax(const vector<Vecteur2D> & points, Vecteur2D & basGauche, Vecteur2D & hautDroit);

/** 4.3.1 : les 4 coins, dans le sens direct, d'un rectangle un peu plus grand que tous les points */
vector<Vecteur2D> initialiserBoite(const vector<Vecteur2D> & points);

#endif //GALERIE_NUAGE_H
