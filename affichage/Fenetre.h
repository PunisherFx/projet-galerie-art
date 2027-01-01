/*
 * Fenetre.h
 *
 * Fenêtre de dessin vue du côté C++ : traduit les éléments du graphe en lignes de texte pour le serveur Java.
 * C'est le paramètre FENETRE des méthodes template dessine(...) du cours (version template du design pattern visiteur).
 *
 * L'info des sommets doit avoir une position : soit c'est un Vecteur2D, soit on écrit à côté de son type une fonction
 *      Vecteur2D position(const MonInfo & info)
 */

#ifndef FENETRE_H_
#define FENETRE_H_

#include <sstream>
#include <string>
#include <vector>
#include <Vecteur2D.h>
#include <Sommet.h>
#include <Arete.h>
#include <SocketPerso.h>

using namespace std;

template <class R, class S, class T> class Face; // sera définie dans Face.h

inline const Vecteur2D & position(const Vecteur2D & v) { return v; }

/** couleur au format "#rrggbb". taille en pixels : épaisseur d'un trait, rayon d'un rond ou d'une croix, hauteur d'un texte */
class Pinceau
{
public:
string couleur;
double taille;

Pinceau(const string & couleur, const double taille) : couleur(couleur), taille(taille) {}
};

class Fenetre
{
SocketPerso socket;

/** envoie type;couleur;taille;x1;y1;x2;y2;... */
void envoie(const string & type, const Pinceau & pinceau, const vector<Vecteur2D> & points)
{
ostringstream o;
o << type << ';' << pinceau.couleur << ';' << pinceau.taille;
for (const Vecteur2D & p : points) o << ';' << p.x << ';' << p.y;
socket.envoieLigne(o.str());
}

public:

// on peut changer ces pinceaux entre 2 dessins, par exemple pour dessiner les gardiens en rouge
Pinceau pinceauSommets, pinceauAretes, pinceauFaces;

/** ouvre une fenêtre qui montre le rectangle [basGauche, hautDroit] du plan */
Fenetre(const string & titre, const Vecteur2D & basGauche, const Vecteur2D & hautDroit,
        const string & adresse = "127.0.0.1", const int port = 9111)
: socket(adresse, port), pinceauSommets("#1f4e79", 3), pinceauAretes("#7f8c8d", 1), pinceauFaces("#eaf2f8", 0)
{
ostringstream o;
o << "fenetre;" << basGauche.x << ';' << basGauche.y << ';' << hautDroit.x << ';' << hautDroit.y << ';' << titre;
socket.envoieLigne(o.str());
}

void dessineContour(const vector<Vecteur2D> & contour, const Pinceau & pinceau) { envoie("polygone", pinceau, contour); }

void dessineCroix(const Vecteur2D & p, const Pinceau & pinceau) { envoie("croix", pinceau, { p }); }

void ecrit(const string & texte, const Vecteur2D & p, const Pinceau & pinceau)
{
ostringstream o;
o << "texte;" << pinceau.couleur << ';' << pinceau.taille << ';' << p.x << ';' << p.y << ';' << texte;
socket.envoieLigne(o.str());
}

//------------ méthodes appelées par Sommet::dessine, Arete::dessine et Face::dessine ---------------

template <class T>
bool dessine(const Sommet<T> * s)
{
envoie("rond", pinceauSommets, { position(s->info) });
return true;
}

template <class S, class T>
bool dessine(const Arete<S,T> * a)
{
envoie("segment", pinceauAretes, { position(a->debut()->info), position(a->fin()->info) });
return true;
}

/** compilée seulement quand on dessine un BRep : Face.h n'est pas encore nécessaire */
template <class R, class S, class T>
bool dessine(const Face<R,S,T> * f)
{
envoie("triangle", pinceauFaces, { position(f->contour[0].debut()->info),
                                   position(f->contour[1].debut()->info),
                                   position(f->contour[2].debut()->info) });
return true;
}
};

#endif /* FENETRE_H_ */
