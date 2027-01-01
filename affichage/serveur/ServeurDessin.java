package serveur;

import java.io.IOException;
import java.net.InetAddress;
import java.net.ServerSocket;
import serveur.gestionnaire.Gestion;
import serveur.gestionnaire.GestionCOR;
import serveur.reseau.Interlocuteur;

/** Attend les programmes C++ et confie chacun d'eux à un Interlocuteur. */
public class ServeurDessin {

    private static final int PORT = 9111; // le même que dans Fenetre.h

    public static void main(String[] args) throws IOException {
        Gestion gestion = GestionCOR.creeChaine();
        // 127.0.0.1 : seuls les programmes de cette machine peuvent se connecter
        try (ServerSocket serveur = new ServerSocket(PORT, 50, InetAddress.getByName("127.0.0.1"))) {
            System.out.println("Serveur de dessin en attente sur le port " + PORT + " (Ctrl+C pour quitter)");
            while (true) new Interlocuteur(serveur.accept(), gestion).start();
        }
    }
}
