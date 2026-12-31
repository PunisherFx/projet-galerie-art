package serveur.reseau;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import serveur.FenetreDessin;
import serveur.gestionnaire.Gestion;

/** Dialogue avec un programme C++, dans son propre thread. Une connexion = une fenêtre. */
public class Interlocuteur extends Thread {

    private final Socket socket;
    private final Gestion gestion;

    public Interlocuteur(Socket socket, Gestion gestion) {
        this.socket = socket;
        this.gestion = gestion;
    }

    @Override
    public void run() {
        try (Socket s = socket; // fermée automatiquement à la fin du try
             BufferedReader lecteur = new BufferedReader(new InputStreamReader(s.getInputStream(), StandardCharsets.UTF_8))) {

            FenetreDessin fenetre = ouvreFenetre(lecteur.readLine());
            for (String ligne = lecteur.readLine(); ligne != null; ligne = lecteur.readLine()) traite(ligne, fenetre);
        } catch (Exception e) {
            System.err.println("Connexion interrompue : " + e.getMessage());
        }
    }

    /** une ligne incorrecte est signalée, mais n'arrête pas le dessin */
    private void traite(String ligne, FenetreDessin fenetre) {
        try {
            fenetre.ajoute(gestion.gere(new Paquet(ligne)));
        } catch (IllegalArgumentException e) {
            System.err.println("Ligne ignorée : " + ligne + " (" + e.getMessage() + ")");
        }
    }

    /** ligne = fenetre;xMin;yMin;xMax;yMax;titre */
    private static FenetreDessin ouvreFenetre(String ligne) throws Exception {
        String[] c = ligne == null ? new String[0] : ligne.split(";", 6);
        if (c.length < 6 || !c[0].equals("fenetre")) throw new IOException("la première ligne doit ouvrir une fenêtre");
        return FenetreDessin.ouvre(c[5], Double.parseDouble(c[1]), Double.parseDouble(c[2]),
                                         Double.parseDouble(c[3]), Double.parseDouble(c[4]));
    }
}
