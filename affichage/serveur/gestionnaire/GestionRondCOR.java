package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Un rond plein : un sommet ou un gardien. */
class GestionRondCOR extends GestionCOR {

    GestionRondCOR(GestionCOR suivant) { super(suivant); }

    @Override
    protected boolean reconnait(Paquet paquet) { return paquet.type.equals("rond"); }

    @Override
    protected Consumer<IDessinateur> traite(Paquet paquet) {
        double[] p = paquet.points(1);
        return d -> d.rond(p[0], p[1], paquet.couleur, paquet.taille);
    }
}
