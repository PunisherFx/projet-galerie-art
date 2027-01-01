package serveur.reseau;

import java.awt.Color;

/**
 * Ce qu'on sait dessiner, sans dire avec quelle bibliothèque.
 * Les coordonnées sont celles du musée. Les tailles sont en pixels.
 */
public interface IDessinateur {

    void segment(double x1, double y1, double x2, double y2, Color couleur, double epaisseur);

    void rond(double x, double y, Color couleur, double rayon);

    void croix(double x, double y, Color couleur, double rayon);

    /** points = x1, y1, x2, y2, ... Le dernier point est relié au premier */
    void polygone(double[] points, Color couleur, double epaisseur);

    void polygonePlein(double[] points, Color couleur);

    void texte(String texte, double x, double y, Color couleur, double hauteur);
}
