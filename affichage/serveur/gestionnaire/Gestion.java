package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Transforme un paquet reçu en dessin. */
public interface Gestion {

    /**
     * Retourne le dessin à faire, sous la forme d'une action qu'on peut rejouer sur n'importe quel dessinateur.
     * Lance une IllegalArgumentException si le paquet est incorrect.
     */
    Consumer<IDessinateur> gere(Paquet paquet);
}
