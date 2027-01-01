//
// Created by 33678 on 29/12/2026.
//

#include "triangulation/Nuage.h"
#include "triangulation/Contour.h"
#include "outils/Vecteur2D.h"
#include "graphe/Face.h"
#include "graphe/BRep.h"
#include "triangulation/Triangulation.h"
#include <iostream>



using namespace std;

// void testerEstDansTriangle()
// {
//     Triangulation t;
//
//     Vecteur2D A(0, 0);
//     Vecteur2D B(10, 0);
//     Vecteur2D C(5, 10);
//
//     Vecteur2D P1(5, 5);   // À l'intérieur
//     Vecteur2D P2(15, 5);  // À l'extérieur
//     Vecteur2D P3(5, 0);   // Sur une arête
//
//     cout << "P1 : " << t.estDansTriangle(P1, A, B, C) << endl;
//     cout << "P2 : " << t.estDansTriangle(P2, A, B, C) << endl;
//     cout << "P3 : " << t.estDansTriangle(P3, A, B, C) << endl;
// }
// void testerTriangulation() {
//     Triangulation triangulation;
//
//     // Création de la boîte avec ses 2 triangles
//     triangulation.initialiserTriangulation(
//         0, 10, 0, 10
//     );
//
//     // Triangle ABC : partie inférieure droite
//     Vecteur2D P1(8, 2);
//
//     // Triangle ACD : partie supérieure gauche
//     Vecteur2D P2(2, 8);
//
//     // Point extérieur à la boîte
//     Vecteur2D P3(15, 15);
//
//     // Test du premier triangle
//     Face<int, int, Vecteur2D>* face1 =
//         triangulation.trouverFaceContenant(P1);
//
//     cout << "P1 (triangle ABC) : "
//          << (face1 != NULL ? "Trouve" : "Non trouve")
//          << endl;
//
//     // Test du deuxième triangle
//     Face<int, int, Vecteur2D>* face2 =
//         triangulation.trouverFaceContenant(P2);
//
//     cout << "P2 (triangle ACD) : "
//          << (face2 != NULL ? "Trouve" : "Non trouve")
//          << endl;
//
//     // Test extérieur
//     Face<int, int, Vecteur2D>* face3 =
//         triangulation.trouverFaceContenant(P3);
//
//     cout << "P3 (exterieur) : "
//          << (face3 != NULL ? "Trouve" : "Non trouve")
//          << endl;
// }
// void testInsererPoint() {
//     // TEST 1 : insertion dans ABC
//     cout << "===== TEST 1 : TRIANGLE ABC =====" << endl;
//
//     Triangulation t1;
//
//     t1.initialiserTriangulation(0, 10, 0, 10);
//
//     cout << "Avant insertion :" << endl;
//     t1.afficherStatistiques();
//
//     t1.insererPoint(Vecteur2D(8, 2));
//
//     cout << "Apres insertion :" << endl;
//     t1.afficherStatistiques();
//
//
//     // TEST 2 : insertion dans ACD
//     cout << endl;
//     cout << "===== TEST 2 : TRIANGLE ACD =====" << endl;
//
//     Triangulation t2;
//
//     t2.initialiserTriangulation(0, 10, 0, 10);
//
//     cout << "Avant insertion :" << endl;
//     t2.afficherStatistiques();
//
//     t2.insererPoint(Vecteur2D(2, 8));
//
//     cout << "Apres insertion :" << endl;
//     t2.afficherStatistiques();
// }
// void testEstSurArete() {
//     Triangulation triangulation;
//
//     Vecteur2D A(0, 0);
//     Vecteur2D B(10, 0);
//
//     // P1 : sur le segment AB
//     Vecteur2D P1(5, 0);
//
//     // P2 : aligné mais en dehors du segment
//     Vecteur2D P2(15, 0);
//
//     // P3 : pas aligné avec AB
//     Vecteur2D P3(5, 2);
//
//     cout << "===== TEST EST SUR ARETE =====" << endl;
//
//     cout << "P1 (sur AB) : "
//          << triangulation.estSurArete(P1, A, B)
//          << endl;
//
//     cout << "P2 (hors AB) : "
//          << triangulation.estSurArete(P2, A, B)
//          << endl;
//
//     cout << "P3 (pas aligne) : "
//          << triangulation.estSurArete(P3, A, B)
//          << endl;
// }
// void testAreteAdjacente() {
//     BRep<int, int, Vecteur2D> brep;
//
//     // Création des 4 sommets
//     Sommet<Vecteur2D>* A = brep.creeSommet(Vecteur2D(0, 0));
//     Sommet<Vecteur2D>* B = brep.creeSommet(Vecteur2D(10, 0));
//     Sommet<Vecteur2D>* C = brep.creeSommet(Vecteur2D(5, 5));
//     Sommet<Vecteur2D>* D = brep.creeSommet(Vecteur2D(5, -5));
//
//     // Création des 5 arêtes
//     Arete<int, Vecteur2D>* AB = brep.creeArete(0, A, B);
//     Arete<int, Vecteur2D>* BC = brep.creeArete(0, B, C);
//     Arete<int, Vecteur2D>* CA = brep.creeArete(0, C, A);
//     Arete<int, Vecteur2D>* BD = brep.creeArete(0, B, D);
//     Arete<int, Vecteur2D>* DA = brep.creeArete(0, D, A);
//
//     // Création des deux faces
//     Arete<int, Vecteur2D>* triangle1[3] = {AB, BC, CA};
//     Arete<int, Vecteur2D>* triangle2[3] = {AB, BD, DA};
//
//     brep.creeFace(0, triangle1);
//     brep.creeFace(0, triangle2);
//
//     // Recherche des faces adjacentes à AB
//     PElement<Face<int, int, Vecteur2D>>* resultat = brep.facesAdjacentes(AB);
//
//     cout << "Nombre de faces adjacentes a AB : "
//          << PElement<Face<int, int, Vecteur2D>>::taille(resultat)
//          << endl;
//
//     // Affichage des faces trouvées
//     int numero = 1;
//
//     for (PElement<Face<int, int, Vecteur2D>>* l = resultat;
//          l != NULL;
//          l = l->s)
//     {
//         cout << "\nFace trouvee " << numero++ << endl;
//         cout << (string)*l->v << endl;
//     }
//
//     // Libération des maillons temporaires
//     PElement<Face<int, int, Vecteur2D>>::efface1(resultat);
//
// }
// void pointArete() {
//     cout << "======================================" << endl;
//     cout << " TEST 1 : ARETE FRONTIERE" << endl;
//     cout << "======================================" << endl;
//
//     Triangulation t1;
//
//     t1.initialiserTriangulation(0, 10, 0, 10);
//
//     cout << "\nAvant insertion :" << endl;
//     t1.afficherStatistiques();
//
//     // Point au milieu de l'arete du bas
//     bool resultat1 = t1.insererPointSurArete(Vecteur2D(5, 0));
//
//     cout << "\nInsertion reussie : " << resultat1 << endl;
//
//     cout << "\nApres insertion :" << endl;
//     t1.afficherStatistiques();
//
//
//     cout << "\n\n======================================" << endl;
//     cout << " TEST 2 : ARETE INTERIEURE" << endl;
//     cout << "======================================" << endl;
//
//     Triangulation t2;
//
//     t2.initialiserTriangulation(0, 10, 0, 10);
//
//     cout << "\nAvant insertion :" << endl;
//     t2.afficherStatistiques();
//
//     // Point au milieu de la diagonale AC
//     bool resultat2 = t2.insererPointSurArete(Vecteur2D(5, 5));
//
//     cout << "\nInsertion reussie : " << resultat2 << endl;
//
//     cout << "\nApres insertion :" << endl;
//     t2.afficherStatistiques();
// }
// void testInsertionN2() {
//     Triangulation t;
//
//     t.initialiserTriangulation(0, 10, 0, 10);
//
//     Vecteur2D points[5] =
//     {
//         Vecteur2D(2, 2),
//         Vecteur2D(8, 2),
//         Vecteur2D(5, 5),
//         Vecteur2D(3, 7),
//         Vecteur2D(7, 8)
//     };
//
//     cout << "Avant insertion :" << endl;
//     t.afficherStatistiques();
//
//     bool resultat = t.insererPoints(points, 5);
//
//     cout << "\nResultat : " << resultat << endl;
// }
//
// void testFichierNuage() {
//     int nbPoints;
//     int nbContour;
//     int nbPointsFiltres;
//     int nbPointsN2;
//
//     // ==========================================
//     // 1. LECTURE DES FICHIERS
//     // ==========================================
//
//     Vecteur2D* points =
//         lireNuage("Donnees/nuageBrut_general.txt", nbPoints);
//
//     Vecteur2D* contour =
//         lireNuage("Donnees/contour_raffine_general.txt", nbContour);
//
//     if (points == NULL || contour == NULL)
//     {
//         cout << "Erreur lors de la lecture des fichiers." << endl;
//
//         delete[] points;
//         delete[] contour;
//
//         return 1;
//     }
//
//     // ==========================================
//     // 2. FILTRAGE DU NUAGE : CONSTRUCTION DE N1
//     // ==========================================
//
//     Vecteur2D* nuageFiltre = pointsDansContour(
//         points, nbPoints,
//         contour, nbContour,
//         nbPointsFiltres
//     );
//
//     cout << "Nombre de points initiaux : "
//          << nbPoints << endl;
//
//     cout << "Nombre de points du contour : "
//          << nbContour << endl;
//
//     cout << "Nombre de points conserves : "
//          << nbPointsFiltres << endl;
//
//     // ==========================================
//     // 3. CONSTRUCTION DE N2
//     // ==========================================
//
//     Vecteur2D* N2 = construireN2(
//         nuageFiltre,
//         nbPointsFiltres,
//         contour,
//         nbContour,
//         nbPointsN2
//     );
//
//     cout << "Nombre de points dans N2 : "
//          << nbPointsN2 << endl;
//
//     // ==========================================
//     // 4. CALCUL DE LA BOITE ENGLOBANTE
//     // ==========================================
//
//     double xmin, xmax, ymin, ymax;
//
//     minMax(
//         N2,
//         nbPointsN2,
//         xmin, xmax,
//         ymin, ymax
//     );
//
//     cout << "\n===== BOITE ENGLOBANTE =====" << endl;
//
//     cout << "X min : " << xmin << endl;
//     cout << "X max : " << xmax << endl;
//     cout << "Y min : " << ymin << endl;
//     cout << "Y max : " << ymax << endl;
//
//     // ==========================================
//     // 5. INITIALISATION DE LA TRIANGULATION
//     // ==========================================
//
//     Triangulation triangulation;
//
//     triangulation.initialiserTriangulation(
//         xmin, xmax,
//         ymin, ymax
//     );
//
//     cout << "\n===== TRIANGULATION INITIALE =====" << endl;
//
//     triangulation.afficherStatistiques();
//
//     // ==========================================
//     // 6. INSERTION DE TOUS LES POINTS DE N2
//     // ==========================================
//
//     cout << "\n===== INSERTION DES POINTS =====" << endl;
//
//     bool resultat = triangulation.insererPoints(
//         N2,
//         nbPointsN2
//     );
//
//     if (!resultat)
//     {
//         cout << "\nErreur pendant la triangulation." << endl;
//     }
//     else
//     {
//         cout << "\nTriangulation de N2 terminee !" << endl;
//     }
//
//     // ==========================================
//     // 7. STATISTIQUES FINALES
//     // ==========================================
//
//     cout << "\n===== RESULTAT FINAL =====" << endl;
//
//     triangulation.afficherStatistiques();
//
//     // ==========================================
//     // 8. LIBERATION DE LA MEMOIRE
//     // ==========================================
//
//     delete[] N2;
//     delete[] points;
//     delete[] contour;
//     delete[] nuageFiltre;
//
//
// }
//
// int main()
// {
//     int nbPoints;
//     int nbContour;
//     int nbPointsFiltres;
//
//     Vecteur2D* points = lireNuage("Donnees/nuageBrut_general.txt", nbPoints);
//     Vecteur2D* contour = lireNuage("Donnees/contour_raffine_general.txt", nbContour);
//
//     Vecteur2D* nuageFiltre = pointsDansContour(
//         points, nbPoints,
//         contour, nbContour,
//         nbPointsFiltres
//     );
//
//     cout << "Nombre de points initiaux : " << nbPoints << endl;
//     cout << "Nombre de points du contour : " << nbContour << endl;
//     cout << "Nombre de points conserves : " << nbPointsFiltres << endl;
//
//     int nbPointsN2;
//
//     Vecteur2D* N2 = construireN2(nuageFiltre,nbPointsFiltres,contour,nbContour,nbPointsN2);
//
//     cout << "Nombre de points dans N2 : " << nbPointsN2 << endl;
//
//     double xmin, xmax, ymin, ymax;
//
//     minMax(N2, nbPointsN2, xmin, xmax, ymin, ymax);
//
//     cout << "X min : " << xmin << endl;
//     cout << "X max : " << xmax << endl;
//     cout << "Y min : " << ymin << endl;
//     cout << "Y max : " << ymax << endl;
//
//     Vecteur2D sommets[4];
//
//     initialiserBoite(xmin, xmax, ymin, ymax, sommets);
//
//     for (int i = 0; i < 4; i++) {
//         cout << "Sommet " << i << " : " << sommets[i] << endl;
//     }
//
//     delete[] N2;
//
//     delete[] points;
//     delete[] contour;
//     delete[] nuageFiltre;
//
//     //TEST DE LA FACE
//     BRep<int, int, Vecteur2D> brep;
//
//     // Création des sommets
//     auto A = brep.creeSommet(Vecteur2D(0, 0));
//     auto B = brep.creeSommet(Vecteur2D(4, 0));
//     auto C = brep.creeSommet(Vecteur2D(2, 3));
//
//     // Création des trois arêtes
//     auto AB = brep.creeArete(0, A, B);
//     auto BC = brep.creeArete(0, B, C);
//     auto CA = brep.creeArete(0, C, A);
//
//     // Tableau des arêtes
//     Arete<int, Vecteur2D>* aretes[3] = {AB, BC, CA};
//
//     // Création de la face
//     auto face = brep.creeFace(0, aretes);
//
//     // Affichage des arcs
//     for (int i = 0; i < 3; i++)
//     {
//         cout << "Arc " << i << " : "
//              << face->contour[i].debut()->info
//              << " -> "
//              << face->contour[i].fin()->info
//              << endl;
//     }
//
//     //TRIANGULATION
//     Triangulation triangulation;
//
//     // Coordonnées de la boîte englobante
//     double xmin1 = 1;
//     double xmax1 = 32;
//     double ymin1 = -1;
//     double ymax1 = 19;
//
//     // Initialisation de la triangulation
//     triangulation.initialiserTriangulation(
//         xmin1, xmax1, ymin1, ymax1
//     );
//
//     cout << "Initialisation de la triangulation terminee !" << endl;
//     triangulation.afficherStatistiques();
//     testerEstDansTriangle();
//     testerTriangulation();
//     testInsererPoint();
//     testEstSurArete();
//     testAreteAdjacente();
//     pointArete();
//     testInsertionN2();
//
//     return 0;
// }

int main()
{
    int nbPoints;
    int nbContour;
    int nbPointsFiltres;
    int nbPointsN2;

    // ==========================================
    // 1. LECTURE DES FICHIERS
    // ==========================================

    Vecteur2D* points =
        lireNuage("donnees/nuageBrut_general.txt", nbPoints);

    Vecteur2D* contour =
        lireNuage("donnees/contour_raffine_general.txt", nbContour);

    if (points == NULL || contour == NULL)
    {
        cout << "Erreur lors de la lecture des fichiers." << endl;

        delete[] points;
        delete[] contour;

        return 1;
    }

    // ==========================================
    // 2. FILTRAGE DU NUAGE : CONSTRUCTION DE N1
    // ==========================================

    Vecteur2D* nuageFiltre = pointsDansContour(
        points, nbPoints,
        contour, nbContour,
        nbPointsFiltres
    );

    cout << "Nombre de points initiaux : "
         << nbPoints << endl;

    cout << "Nombre de points du contour : "
         << nbContour << endl;

    cout << "Nombre de points conserves : "
         << nbPointsFiltres << endl;

    // ==========================================
    // 3. CONSTRUCTION DE N2
    // ==========================================

    Vecteur2D* N2 = construireN2(
        nuageFiltre,
        nbPointsFiltres,
        contour,
        nbContour,
        nbPointsN2
    );

    cout << "Nombre de points dans N2 : "
         << nbPointsN2 << endl;

    // ==========================================
    // 4. CALCUL DE LA BOITE ENGLOBANTE
    // ==========================================

    double xmin, xmax, ymin, ymax;

    minMax(
        N2,
        nbPointsN2,
        xmin, xmax,
        ymin, ymax
    );

    cout << "\n===== BOITE ENGLOBANTE =====" << endl;

    cout << "X min : " << xmin << endl;
    cout << "X max : " << xmax << endl;
    cout << "Y min : " << ymin << endl;
    cout << "Y max : " << ymax << endl;

    // ==========================================
    // 5. INITIALISATION DE LA TRIANGULATION
    // ==========================================

    Triangulation triangulation;

    triangulation.initialiserTriangulation(
        xmin, xmax,
        ymin, ymax
    );

    cout << "\n===== TRIANGULATION INITIALE =====" << endl;

    triangulation.afficherStatistiques();

    // ==========================================
    // 6. INSERTION DE TOUS LES POINTS DE N2
    // ==========================================

    cout << "\n===== INSERTION DES POINTS =====" << endl;

    bool resultat = triangulation.insererPoints(
        N2,
        nbPointsN2
    );

    if (!resultat)
    {
        cout << "\nErreur pendant la triangulation." << endl;
    }
    else
    {
        cout << "\nTriangulation de N2 terminee !" << endl;
        triangulation.nettoyer(contour, nbContour);
    }

    // ==========================================
    // 7. STATISTIQUES FINALES
    // ==========================================

    cout << "\n===== RESULTAT FINAL =====" << endl;

    triangulation.afficherStatistiques();

    // ==========================================
    // 8. LIBERATION DE LA MEMOIRE
    // ==========================================

    delete[] N2;
    delete[] points;
    delete[] contour;
    delete[] nuageFiltre;

    return resultat ? 0 : 1;
}