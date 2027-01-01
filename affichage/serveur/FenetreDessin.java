package serveur;

import java.awt.Color;
import java.awt.Dimension;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.util.ArrayList;
import java.util.List;
import java.util.function.Consumer;
import javax.swing.JFrame;
import javax.swing.JPanel;
import javax.swing.SwingUtilities;
import serveur.reseau.DessinateurAWT;
import serveur.reseau.IDessinateur;
import serveur.reseau.TransformationEcran;

/** Une fenêtre qui garde les dessins reçus, et les refait à chaque changement de taille. */
public class FenetreDessin extends JPanel {

    private final double xMin, yMin, xMax, yMax; // la partie du plan à montrer
    private final List<Consumer<IDessinateur>> dessins = new ArrayList<>(); // utilisée seulement par le thread de Swing

    private FenetreDessin(String titre, double xMin, double yMin, double xMax, double yMax) {
        this.xMin = xMin;
        this.yMin = yMin;
        this.xMax = xMax;
        this.yMax = yMax;
        setBackground(Color.WHITE);
        setPreferredSize(new Dimension(900, 700));

        JFrame cadre = new JFrame(titre);
        cadre.setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE); // les autres fenêtres restent ouvertes
        cadre.add(this);
        cadre.pack();
        cadre.setLocationByPlatform(true);
        cadre.setVisible(true);
    }

    /** ouvre une fenêtre et attend qu'elle soit prête. Swing demande de tout faire dans son propre thread */
    public static FenetreDessin ouvre(String titre, double xMin, double yMin, double xMax, double yMax) throws Exception {
        FenetreDessin[] resultat = new FenetreDessin[1]; // un tableau, car une lambda ne peut pas modifier une variable locale
        SwingUtilities.invokeAndWait(() -> resultat[0] = new FenetreDessin(titre, xMin, yMin, xMax, yMax));
        return resultat[0];
    }

    public void ajoute(Consumer<IDessinateur> dessin) {
        SwingUtilities.invokeLater(() -> {
            dessins.add(dessin);
            repaint();
        });
    }

    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);
        TransformationEcran t = new TransformationEcran(xMin, yMin, xMax, yMax, getWidth(), getHeight());
        IDessinateur dessinateur = new DessinateurAWT((Graphics2D) g, t);
        for (Consumer<IDessinateur> dessin : dessins) dessin.accept(dessinateur);
    }
}
