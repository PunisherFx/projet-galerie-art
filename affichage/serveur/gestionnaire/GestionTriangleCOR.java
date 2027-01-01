package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Un triangle plein : une face du graphe. */
class GestionTriangleCOR extends GestionCOR {

    GestionTriangleCOR(GestionCOR suivant) { super(suivant); }

    @Override
    protected boolean reconnait(Paquet paquet) { return paquet.type.equals("triangle"); }

    @Override
    protected Consumer<IDessinateur> traite(Paquet paquet) {
        double[] p = paquet.points(3);
        return d -> d.polygonePlein(p, paquet.couleur);
    }
}
