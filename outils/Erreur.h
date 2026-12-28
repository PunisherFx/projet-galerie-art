/*
 * Erreur.h
 *
 * Exception lancée par toutes les classes du projet
 */

#ifndef ERREUR_H_
#define ERREUR_H_

#include <stdexcept>
#include <string>

using namespace std;

class Erreur : public runtime_error
{
public:
explicit Erreur(const string & message) : runtime_error("Erreur : " + message) {}

/** lance une Erreur si condition est vraie (déclencher une exception ) ca nous permet d'éviter les
 * conditions if else pour lancer une exception
 */
static void lanceSi(const bool condition, const string & message) { if (condition) throw Erreur(message); }
};

#endif /* ERREUR_H_ */
