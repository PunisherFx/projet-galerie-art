package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Une croix : un point du nuage. */
class GestionCroixCOR extends GestionCOR {

    GestionCroixCOR(GestionCOR suivant) { super(suivant); }

    @Override
    protected boolean reconnait(Paquet paquet) { return paquet.type.equals("croix"); }

    @Override
    protected Consumer<IDessinateur> traite(Paquet paquet) {
        double[] p = paquet.points(1);
        return d -> d.croix(p[0], p[1], paquet.couleur, paquet.taille);
    }
}
