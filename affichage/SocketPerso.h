/*
 * SocketPerso.h
 *
 * Connexion TCP vers le serveur de dessin. On y envoie des lignes de texte.
 *
 * Aucun fichier système n'est inclus ici : sous Windows, winsock2.h définit un type "byte"
 * qui est ambigu avec std::byte dès qu'on écrit "using namespace std".
 * Tout ce qui dépend du système reste donc dans SocketPerso.cpp
 */

#ifndef SOCKETPERSO_H_
#define SOCKETPERSO_H_

#include <string>

class SocketPerso
{
long long descripteur; // numéro de la socket donné par le système (assez grand pour Windows et Linux)

public:

/** se connecte au serveur. adresse est une adresse IPv4, par exemple "127.0.0.1". Lance une Erreur en cas d'échec */
SocketPerso(const std::string & adresse, int port);

/** ferme la connexion : le serveur reçoit quand même tout ce qui a été envoyé */
~SocketPerso();

// une connexion n'a qu'un seul propriétaire : une copie la fermerait 2 fois
SocketPerso(const SocketPerso &) = delete;
SocketPerso & operator = (const SocketPerso &) = delete;

/** envoie ligne suivie d'un retour à la ligne. Lance une Erreur si la connexion est perdue */
void envoieLigne(const std::string & ligne);
};

#endif /* SOCKETPERSO_H_ */
