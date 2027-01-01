/*
 * SocketPerso.cpp
 *
 * Les seules lignes du projet qui dépendent du système (Windows ou Linux)
 */

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
#endif

#include <SocketPerso.h>
#include <Erreur.h>

namespace
{

#ifdef _WIN32

typedef SOCKET Descripteur;
const Descripteur INVALIDE = INVALID_SOCKET;
const int OPTIONS_ENVOI = 0;

void fermeDescripteur(Descripteur d) { closesocket(d); }

/** Windows demande d'ouvrir sa bibliothèque réseau avant la première socket, et de la fermer à la fin */
class Reseau
{
public:
Reseau()
{
WSADATA infos;
Erreur::lanceSi(WSAStartup(MAKEWORD(2, 2), &infos) != 0, "impossible de démarrer le réseau de Windows");
}
~Reseau() { WSACleanup(); }
};

#else

typedef int Descripteur;
const Descripteur INVALIDE = -1;
const int OPTIONS_ENVOI = MSG_NOSIGNAL; // sinon Linux tue le programme si le serveur est fermé

void fermeDescripteur(Descripteur d) { close(d); }

class Reseau {}; // rien à faire sous Linux

#endif

/** design pattern Singleton : le réseau est démarré une seule fois, au premier appel */
void demarreReseau() { static Reseau reseau; (void) reseau; }

}

SocketPerso::SocketPerso(const std::string & adresse, int port)
{
demarreReseau();

sockaddr_in serveur = {};
serveur.sin_family = AF_INET;
serveur.sin_port = htons((unsigned short) port); // les octets d'un entier voyagent dans l'ordre du réseau
Erreur::lanceSi(inet_pton(AF_INET, adresse.c_str(), &serveur.sin_addr) != 1, "adresse incorrecte : " + adresse);

Descripteur d = socket(AF_INET, SOCK_STREAM, 0); // SOCK_STREAM = TCP
Erreur::lanceSi(d == INVALIDE, "impossible de créer la socket");

const bool connecte = connect(d, (sockaddr *) &serveur, sizeof(serveur)) == 0;
if (!connecte) fermeDescripteur(d); // le destructeur n'est pas appelé quand le constructeur lance une exception
Erreur::lanceSi(!connecte, "le serveur de dessin ne répond pas, il faut le lancer avant le programme C++");
descripteur = (long long) d;
}

SocketPerso::~SocketPerso() { fermeDescripteur((Descripteur) descripteur); }

void SocketPerso::envoieLigne(const std::string & ligne)
{
Erreur::lanceSi(ligne.find('\n') != std::string::npos, "un message doit tenir sur une seule ligne");
const std::string message = ligne + "\n";

// send peut n'envoyer qu'une partie du message : on recommence jusqu'à la fin
for (size_t envoyes = 0; envoyes < message.size(); )
  {
  const long long n = send((Descripteur) descripteur, message.data() + envoyes, (int) (message.size() - envoyes), OPTIONS_ENVOI);
  Erreur::lanceSi(n <= 0, "la connexion avec le serveur de dessin est perdue");
  envoyes += (size_t) n;
  }
}
