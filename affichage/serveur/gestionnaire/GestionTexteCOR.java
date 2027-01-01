package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Un texte court : le numéro d'un sommet. Le texte est placé après les coordonnées. */
class GestionTexteCOR extends GestionCOR {

    GestionTexteCOR(GestionCOR suivant) { super(suivant); }

    @Override
    protected boolean reconnait(Paquet paquet) { return paquet.type.equals("texte"); }

    @Override
    protected Consumer<IDessinateur> traite(Paquet paquet) {
        double x = paquet.nombre(3), y = paquet.nombre(4);
        String texte = paquet.texte(5);
        return d -> d.texte(texte, x, y, paquet.couleur, paquet.taille);
    }
}
