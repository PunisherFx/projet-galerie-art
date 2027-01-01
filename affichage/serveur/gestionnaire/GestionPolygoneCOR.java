package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/** Un polygone fermé, non rempli : les murs du musée. */
class GestionPolygoneCOR extends GestionCOR {

    GestionPolygoneCOR(GestionCOR suivant) { super(suivant); }

    @Override
    protected boolean reconnait(Paquet paquet) { return paquet.type.equals("polygone"); }

    @Override
    protected Consumer<IDessinateur> traite(Paquet paquet) {
        double[] p = paquet.points();
        return d -> d.polygone(p, paquet.couleur, paquet.taille);
    }
}
