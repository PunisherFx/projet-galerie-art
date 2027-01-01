package serveur.gestionnaire;

import java.util.function.Consumer;
import serveur.reseau.IDessinateur;
import serveur.reseau.Paquet;

/**
 * Un maillon de la chaîne de responsabilité (design pattern Chain Of Responsibility).
 * S'il reconnaît le paquet, il le traite. Sinon, il le passe au maillon suivant.
 */
public abstract class GestionCOR implements Gestion {

    private final GestionCOR suivant; // null pour le dernier maillon

    protected GestionCOR(GestionCOR suivant) { this.suivant = suivant; }

    /** vrai si ce maillon sait traiter ce paquet */
    protected abstract boolean reconnait(Paquet paquet);

    /** traite un paquet reconnu */
    protected abstract Consumer<IDessinateur> traite(Paquet paquet);

    @Override
    public final Consumer<IDessinateur> gere(Paquet paquet) {
        if (reconnait(paquet)) return traite(paquet);
        if (suivant == null) throw new IllegalArgumentException("forme inconnue");
        return suivant.gere(paquet);
    }

    /** la chaîne complète. Pour une nouvelle forme, on écrit un maillon et on l'ajoute ici */
    public static Gestion creeChaine() {
        GestionCOR chaine = null;
        chaine = new GestionTexteCOR(chaine);
        chaine = new GestionCroixCOR(chaine);
        chaine = new GestionPolygoneCOR(chaine);
        chaine = new GestionTriangleCOR(chaine);
        chaine = new GestionRondCOR(chaine);
        chaine = new GestionSegmentCOR(chaine); // en tête, car les arêtes sont les plus nombreuses
        return chaine;
    }
}
