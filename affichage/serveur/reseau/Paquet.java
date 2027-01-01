package serveur.reseau;

import java.awt.Color;
import java.util.Arrays;

/**
 * Une ligne reçue du programme C++, découpée en champs : type;couleur;taille;x1;y1;x2;y2;...
 * Lance une IllegalArgumentException si la ligne est incorrecte.
 */
public class Paquet {

    private static final int PREMIER_POINT = 3; // numéro du champ x1

    public final String type;
    public final Color couleur;
    public final double taille; // épaisseur ou rayon, en pixels
    private final String[] champs;

    public Paquet(String ligne) {
        champs = ligne.split(";", -1);
        type = champs[0];
        couleur = Color.decode(champ(1));
        taille = nombre(2);
        verifie(taille >= 0, "taille négative");
    }

    public double nombre(int i) {
        double x = Double.parseDouble(champ(i));
        verifie(!Double.isNaN(x) && !Double.isInfinite(x), "nombre incorrect");
        return x;
    }

    /** tout ce qui suit, à partir du champ i : le texte a donc le droit de contenir des ; */
    public String texte(int i) {
        champ(i);
        return String.join(";", Arrays.copyOfRange(champs, i, champs.length));
    }

    /** x1, y1, x2, y2, ... avec exactement n points */
    public double[] points(int n) {
        verifie(champs.length == PREMIER_POINT + 2 * n, "il faut " + n + " point(s)");
        double[] points = new double[2 * n];
        for (int i = 0; i < points.length; i++) points[i] = nombre(PREMIER_POINT + i);
        return points;
    }

    /** tous les points du paquet, au moins 3 */
    public double[] points() {
        int n = (champs.length - PREMIER_POINT) / 2;
        verifie(n >= 3, "il faut au moins 3 points");
        return points(n);
    }

    private String champ(int i) {
        verifie(i < champs.length, "il manque des champs");
        return champs[i];
    }

    private static void verifie(boolean condition, String message) {
        if (!condition) throw new IllegalArgumentException(message);
    }
}
