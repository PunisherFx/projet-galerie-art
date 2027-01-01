package serveur.reseau;

/** Passe des coordonnées du musée aux pixels de la fenêtre, sans déformer le dessin. */
public class TransformationEcran {

    private static final int MARGE = 30;

    private final double echelle, decalageX, decalageY;

    public TransformationEcran(double xMin, double yMin, double xMax, double yMax, int largeur, int hauteur) {
        double l = Math.max(xMax - xMin, 1e-9), h = Math.max(yMax - yMin, 1e-9); // évite une division par 0
        // la même échelle en x et en y, sinon le musée serait étiré
        echelle = Math.max(Math.min((largeur - 2 * MARGE) / l, (hauteur - 2 * MARGE) / h), 1e-9);
        // le dessin est centré
        decalageX = largeur / 2.0 - echelle * (xMin + xMax) / 2;
        decalageY = hauteur / 2.0 + echelle * (yMin + yMax) / 2;
    }

    public double x(double x) { return decalageX + echelle * x; }

    /** à l'écran, y augmente vers le bas : d'où le signe moins */
    public double y(double y) { return decalageY - echelle * y; }
}
