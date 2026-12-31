package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Un segment : une arête du graphe. */
class GestionSegmentCOR extends GestionCOR {

    GestionSegmentCOR(GestionCOR suivant) { super(suivant); }

    @Override
    protected boolean reconnait(Paquet paquet) { return paquet.type.equals("segment"); }

    @Override
    protected Consumer<IDessinateur> traite(Paquet paquet) {
        double[] p = paquet.points(2);
        return d -> d.segment(p[0], p[1], p[2], p[3], paquet.couleur, paquet.taille);
    }
}
