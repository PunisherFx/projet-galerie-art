package serveur.reseau;

import java.awt.BasicStroke;
import java.awt.Color;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.geom.Ellipse2D;
import java.awt.geom.Line2D;
import java.awt.geom.Path2D;

/** Dessine avec la bibliothèque AWT de Java. */
public class DessinateurAWT implements IDessinateur {

    private final Graphics2D g;
    private final TransformationEcran t;

    public DessinateurAWT(Graphics2D g, TransformationEcran t) {
        this.g = g;
        this.t = t;
        g.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON); // traits lisses
    }

    @Override
    public void segment(double x1, double y1, double x2, double y2, Color couleur, double epaisseur) {
        prepare(couleur, epaisseur);
        g.draw(new Line2D.Double(t.x(x1), t.y(y1), t.x(x2), t.y(y2)));
    }

    @Override
    public void rond(double x, double y, Color couleur, double rayon) {
        g.setColor(couleur);
        g.fill(new Ellipse2D.Double(t.x(x) - rayon, t.y(y) - rayon, 2 * rayon, 2 * rayon));
    }

    @Override
    public void croix(double x, double y, Color couleur, double rayon) {
        prepare(couleur, 1);
        double cx = t.x(x), cy = t.y(y);
        g.draw(new Line2D.Double(cx - rayon, cy - rayon, cx + rayon, cy + rayon));
        g.draw(new Line2D.Double(cx - rayon, cy + rayon, cx + rayon, cy - rayon));
    }

    @Override
    public void polygone(double[] points, Color couleur, double epaisseur) {
        prepare(couleur, epaisseur);
        g.draw(chemin(points));
    }

    @Override
    public void polygonePlein(double[] points, Color couleur) {
        g.setColor(couleur);
        g.fill(chemin(points));
    }

    @Override
    public void texte(String texte, double x, double y, Color couleur, double hauteur) {
        g.setColor(couleur);
        g.setFont(g.getFont().deriveFont((float) hauteur));
        g.drawString(texte, (float) t.x(x), (float) t.y(y));
    }

    private void prepare(Color couleur, double epaisseur) {
        g.setColor(couleur);
        g.setStroke(new BasicStroke((float) epaisseur));
    }

    /** le polygone fermé, en pixels */
    private Path2D chemin(double[] points) {
        Path2D chemin = new Path2D.Double();
        chemin.moveTo(t.x(points[0]), t.y(points[1]));
        for (int i = 2; i < points.length; i += 2) chemin.lineTo(t.x(points[i]), t.y(points[i + 1]));
        chemin.closePath();
        return chemin;
    }
}
