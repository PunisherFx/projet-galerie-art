//
// Created by kaced on 28/12/2026.
//
/**
 * Lire depuis un fichier texte
 */
#ifndef LECTURE_H
#define LECTURE_H
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Erreur.h>
using namespace std;
// lit la valeur placée après le prochain signe "="
// exemple : dans "nombre de sommets = 4", retourne 4

template <class V>
V lisValeur(istream & is)
{
 string mot;
 while (is >> mot && mot != "=") ;
 V v;
 is >> v;
 Erreur::lanceSi(!is, "fichier mal formé");
 return v;
}


/** lit un fichier qui contient un nombre n puis n éléments */
template <class V>
vector<V> lisListe(const string & nomFichier)
{
 ifstream fichier(nomFichier);
 Erreur::lanceSi(!fichier, "impossible d'ouvrir " + nomFichier);

 int n = 0;
 fichier >> n;
 Erreur::lanceSi(!fichier || n < 0, "fichier mal formé " + nomFichier);
 vector<V> liste(n);
 for (V & v : liste) fichier >> v;
 Erreur::lanceSi(!fichier, "fichier mal formé " + nomFichier);
 return liste;
}

#endif //LECTURE_H
