//
// Created by kaced on 28/12/2026.
//

#ifndef GENERATEURNUAGE_H
#define GENERATEURNUAGE_H

#include <cmath>
#include <random>
#include <vector>
#include <Erreur.h>
#include <Vecteur2D.h>

using namespace std;

/** fabrique les nuages de points des experiences : plusieurs tailles, et 10 nuages differents par taille */
class GenerateurNuage
{
public:
    /** garde 1 point du contour sur k. Plus k est grand, plus le graphe sera petit */
    static vector<Vecteur2D> simplifie(const vector<Vecteur2D> & contour, const int k)
    {
        Erreur::lanceSi(k < 1, "k doit etre au moins egal a 1");

        vector<Vecteur2D> r;
        for (size_t i = 0; i < contour.size(); i += k) r.push_back(contour[i]);

        Erreur::lanceSi(r.size() < 3, "k est trop grand : il reste moins de 3 points");
        return r;
    }

    /** la plus grande distance entre 2 points consecutifs */
    static double calculePas(const vector<Vecteur2D> & contour)
    {
        double pas = 0;
        for (size_t i = 0; i < contour.size(); i++)
        {
            const Vecteur2D & suivant = contour[(i + 1) % contour.size()]; // apres le dernier point, on revient au premier
            pas = max(pas, (suivant - contour[i]).norme());
        }
        return pas;
    }

    /** cree un reseau de triangles equilateraux de cote pas, qui recouvre tout le contour */
    static vector<Vecteur2D> cree(const vector<Vecteur2D> & contour, const double pas, const int graine)
    {
        Erreur::lanceSi(contour.empty(), "le contour est vide");
        Erreur::lanceSi(!(pas > 0), "le pas doit etre strictement positif");

        // le rectangle qui contient le contour : coin bas gauche et coin haut droit
        Vecteur2D basGauche = contour[0], hautDroit = contour[0];
        for (const Vecteur2D & p : contour) Vecteur2D::englobant(p, basGauche, hautDroit);

        mt19937 generateur(graine);
        const double decalageX = pas * hasard(generateur);
        const double decalageY = pas * hasard(generateur);
        const double hauteur = pas * sqrt(3.0) / 2; // hauteur d'un triangle equilateral

        vector<Vecteur2D> nuage;
        int ligne = 0;
        for (double y = basGauche.y - 2 * pas + decalageY; y <= hautDroit.y + pas; y += hauteur)
        {
            const double debut = (ligne % 2 == 0) ? 0 : pas / 2; // une ligne sur deux est decalee d'un demi pas
            for (double x = basGauche.x - 2 * pas + decalageX + debut; x <= hautDroit.x + pas; x += pas)
                nuage.push_back(Vecteur2D(x, y));
            ligne++;
        }
        return nuage;
    }
private:

    /** un nombre au hasard entre 0 et 1, identique sous Windows et sous Linux pour une meme graine */
    static double hasard(mt19937 & generateur) { return generateur() / (double) mt19937::max(); }
};

#endif //GENERATEURNUAGE_H
