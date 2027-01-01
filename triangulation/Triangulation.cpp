//
// Created by 33678 on 30/12/2026.
//

#include <iostream>
#include <cmath>
#include "Triangulation.h"
#include "Nuage.h"
#include "Contour.h"

Triangulation::Triangulation()
{
}

void Triangulation::initialiserTriangulation(double xmin, double xmax, double ymin, double ymax) {
    Vecteur2D pointsBoite[4];
    initialiserBoite(xmin, xmax,ymin, ymax,pointsBoite);

    Sommet<Vecteur2D>* A = maTriangulation.creeSommet(pointsBoite[0]);
    Sommet<Vecteur2D>* B = maTriangulation.creeSommet(pointsBoite[1]);
    Sommet<Vecteur2D>* C = maTriangulation.creeSommet(pointsBoite[2]);
    Sommet<Vecteur2D>* D = maTriangulation.creeSommet(pointsBoite[3]);

    Arete<int, Vecteur2D>* AB = maTriangulation.creeArete(0, A, B);
    Arete<int, Vecteur2D>* BC = maTriangulation.creeArete(0, B, C);
    Arete<int, Vecteur2D>* CD = maTriangulation.creeArete(0, C, D);
    Arete<int, Vecteur2D>* DA = maTriangulation.creeArete(0, D, A);
    Arete<int, Vecteur2D>* AC = maTriangulation.creeArete(0, A, C);


    // 4. Création de la première face ABC
    Arete<int, Vecteur2D>* aretesABC[3] = {
        AB, BC, AC
    };

    maTriangulation.creeFace(0, aretesABC);


    // 5. Création de la deuxième face ACD
    Arete<int, Vecteur2D>* aretesACD[3] = {
        AC, CD, DA
    };

    maTriangulation.creeFace(0, aretesACD);
}

void Triangulation::afficherStatistiques() const
{
    cout << "===== TRIANGULATION =====" << endl;

    cout << "Nombre de sommets : "
         << maTriangulation.nombreSommets() << endl;

    cout << "Nombre d'aretes : "
         << maTriangulation.nombreAretes() << endl;

    cout << "Nombre de faces : "
         << maTriangulation.nombreFaces() << endl;
}

bool Triangulation::estDansTriangle(const Vecteur2D& P, const Vecteur2D& A, const Vecteur2D& B, const Vecteur2D& C ) const {
    const double epsilon = 1e-9;

    double d1 = (B.x - A.x) * (P.y - A.y)
              - (B.y - A.y) * (P.x - A.x);

    double d2 = (C.x - B.x) * (P.y - B.y)
              - (C.y - B.y) * (P.x - B.x);

    double d3 = (A.x - C.x) * (P.y - C.y)
              - (A.y - C.y) * (P.x - C.x);

    bool negatif = (d1 < -epsilon) ||
                   (d2 < -epsilon) ||
                   (d3 < -epsilon);

    bool positif = (d1 > epsilon) ||
                   (d2 > epsilon) ||
                   (d3 > epsilon);

    return !(negatif && positif);
}

Face<int, int, Vecteur2D>* Triangulation::trouverFaceContenant(const Vecteur2D& point){
    PElement<Face<int, int, Vecteur2D>>* courant = maTriangulation.lFaces;

    while (courant != NULL) {
        Face<int, int, Vecteur2D>* face = courant->v;

        Vecteur2D A = face->contour[0].debut()->info;
        Vecteur2D B = face->contour[0].fin()->info;
        Vecteur2D C = face->contour[1].fin()->info;

        if (estDansTriangle(point, A, B, C)) {
            return face;
        }

        courant = courant->s;
    }

    return NULL;
}

bool Triangulation::insererPoint(const Vecteur2D& point)
{
    // 1. Rechercher le triangle contenant le point
    Face<int, int, Vecteur2D>* face = trouverFaceContenant(point);

    if (face == NULL) {
        cout << "Point en dehors de la triangulation." << endl;
        return false;
    }

    // 2. Recuperer les trois sommets
    Sommet<Vecteur2D>* A = face->contour[0].debut();
    Sommet<Vecteur2D>* B = face->contour[0].fin();
    Sommet<Vecteur2D>* C = face->contour[1].fin();

    // 3. Recuperer les trois anciennes aretes
    Arete<int, Vecteur2D>* AB = face->contour[0].arete;
    Arete<int, Vecteur2D>* BC = face->contour[1].arete;
    Arete<int, Vecteur2D>* CA = face->contour[2].arete;

    // 4. Verifier que le point est strictement a l'interieur
    Vecteur2D a = A->info;
    Vecteur2D b = B->info;
    Vecteur2D c = C->info;

    double d1 = (b.x-a.x)*(point.y-a.y)
              - (b.y-a.y)*(point.x-a.x);

    double d2 = (c.x-b.x)*(point.y-b.y)
              - (c.y-b.y)*(point.x-b.x);

    double d3 = (a.x-c.x)*(point.y-c.y)
              - (a.y-c.y)*(point.x-c.x);

    const double epsilon = 1e-9;

    bool positif = d1 > epsilon && d2 > epsilon && d3 > epsilon;
    bool negatif = d1 < -epsilon && d2 < -epsilon && d3 < -epsilon;

    if (!positif && !negatif) {
        return insererPointSurArete(point);
    }

    // 5. Supprimer l'ancienne face uniquement
    if (PElement<Face<int, int, Vecteur2D>>::retire(
            face, maTriangulation.lFaces))
    {
        delete face;
    }
    else
    {
        return false;
    }

    // 6. Creer le nouveau sommet
    Sommet<Vecteur2D>* P = maTriangulation.creeSommet(point);

    // 7. Creer les trois nouvelles aretes
    Arete<int, Vecteur2D>* AP = maTriangulation.creeArete(0, A, P);

    Arete<int, Vecteur2D>* BP = maTriangulation.creeArete(0, B, P);

    Arete<int, Vecteur2D>* CP = maTriangulation.creeArete(0, C, P);

    // 8. Creer le triangle ABP
    Arete<int, Vecteur2D>* aretesABP[3] = {AB, BP, AP};

    maTriangulation.creeFace(0, aretesABP);

    // 9. Creer le triangle BCP
    Arete<int, Vecteur2D>* aretesBCP[3] = {BC, CP, BP};

    maTriangulation.creeFace(0, aretesBCP);

    // 10. Creer le triangle CAP
    Arete<int, Vecteur2D>* aretesCAP[3] = {CA, AP, CP};

    maTriangulation.creeFace(0, aretesCAP);

    // 11. Ameliorer les 3 anciennes aretes
    ameliorer(AB, P);
    ameliorer(BC, P);
    ameliorer(CA, P);

    return true;
}

bool Triangulation::estSurArete(const Vecteur2D& P, const Vecteur2D& A, const Vecteur2D& B) const {
    const double epsilon = 1e-9;
    double determinant = (B.x - A.x) * (P.y - A.y) - (B.y - A.y) * (P.x - A.x);

    if (std::abs(determinant) > epsilon) {
        return false;
    }

    double produit = (P.x - A.x) * (P.x - B.x) + (P.y - A.y) * (P.y - B.y);

    return produit <= epsilon;
}

bool Triangulation::insererPointSurArete(const Vecteur2D& point) {
    const double epsilon = 1e-9;

    // 1. Trouver une face contenant le point
    Face<int, int, Vecteur2D>* face = trouverFaceContenant(point);

    if (face == NULL)
        return false;

    // 2. Vérifier que le point n'est pas déjà un sommet
    for (int i = 0; i < 3; i++)
    {
        Vecteur2D sommet = face->contour[i].debut()->info;

        if (std::abs(point.x - sommet.x) < epsilon &&
            std::abs(point.y - sommet.y) < epsilon)
        {
            cout << "Le point existe deja comme sommet." << endl;
            return false;
        }
    }

    // 3. Chercher l'arête sur laquelle se trouve le point
    Arete<int, Vecteur2D>* ancienneArete = NULL;

    for (int i = 0; i < 3; i++)
    {
        Arete<int, Vecteur2D>* arete = face->contour[i].arete;

        if (estSurArete(point,arete->debut()->info,arete->fin()->info)) {
            ancienneArete = arete;
            break;
        }
    }

    if (ancienneArete == NULL) {
        cout << "Aucune arete trouvee pour ce point." << endl;
        return false;
    }

    // 4. Récupérer les deux extrémités de l'ancienne arête
    Sommet<Vecteur2D>* A = ancienneArete->debut();
    Sommet<Vecteur2D>* B = ancienneArete->fin();

    // 5. Récupérer les faces adjacentes
    PElement<Face<int, int, Vecteur2D>>* listeFaces = maTriangulation.facesAdjacentes(ancienneArete);

    Face<int, int, Vecteur2D>* faces[2] = {NULL, NULL};

    Sommet<Vecteur2D>* opposés[2] = {NULL, NULL};

    Arete<int, Vecteur2D>* aretesAX[2] = {NULL, NULL};
    Arete<int, Vecteur2D>* aretesXB[2] = {NULL, NULL};

    int nombreFaces = 0;

    // 6. Mémoriser les informations de chaque face
    for (PElement<Face<int, int, Vecteur2D>>* l = listeFaces; l != NULL; l = l->s) {
        if (nombreFaces >= 2) {
            PElement<Face<int, int, Vecteur2D>>::efface1(listeFaces);
            cout << "Plus de deux faces adjacentes : erreur." << endl;
            return false;
        }

        Face<int, int, Vecteur2D>* f = l->v;

        Sommet<Vecteur2D>* X = NULL;

        // Chercher le troisième sommet du triangle
        for (int i = 0; i < 3; i++)
        {
            Sommet<Vecteur2D>* s = f->contour[i].debut();

            if (s != A && s != B)
            {
                X = s;
                break;
            }
        }

        if (X == NULL)
        {
            PElement<Face<int, int, Vecteur2D>>::efface1(listeFaces);
            cout << "Impossible de trouver le sommet oppose." << endl;
            return false;
        }

        Arete<int, Vecteur2D>* AX =
            maTriangulation.getAreteParSommets(A, X);

        Arete<int, Vecteur2D>* XB =
            maTriangulation.getAreteParSommets(X, B);

        if (AX == NULL || XB == NULL)
        {
            PElement<Face<int, int, Vecteur2D>>::efface1(listeFaces);
            cout << "Arêtes du triangle introuvables." << endl;
            return false;
        }

        faces[nombreFaces] = f;
        opposés[nombreFaces] = X;
        aretesAX[nombreFaces] = AX;
        aretesXB[nombreFaces] = XB;

        nombreFaces++;
    }

    // 7. Libérer les maillons temporaires
    PElement<Face<int, int, Vecteur2D>>::efface1(listeFaces);

    if (nombreFaces == 0)
        return false;

    // 8. Supprimer les anciennes faces
    for (int i = 0; i < nombreFaces; i++)
    {
        if (PElement<Face<int, int, Vecteur2D>>::retire(
                faces[i], maTriangulation.lFaces))
        {
            delete faces[i];
        }
        else
        {
            cout << "Erreur lors de la suppression d'une face." << endl;
            return false;
        }
    }

    // 9. Supprimer l'ancienne arête devenue isolée
    maTriangulation.effaceAreteIsolee(ancienneArete);

    // 10. Créer le nouveau sommet
    Sommet<Vecteur2D>* P = maTriangulation.creeSommet(point);

    // 11. Créer les deux nouvelles portions de l'ancienne arête
    Arete<int, Vecteur2D>* AP =
        maTriangulation.creeArete(0, A, P);

    Arete<int, Vecteur2D>* PB =
        maTriangulation.creeArete(0, P, B);

    // 12. Reconstruire les triangles
    for (int i = 0; i < nombreFaces; i++)
    {
        Sommet<Vecteur2D>* X = opposés[i];

        Arete<int, Vecteur2D>* XP =
            maTriangulation.creeArete(0, X, P);

        // Triangle AXP
        Arete<int, Vecteur2D>* aretesAXP[3] =
        {
            aretesAX[i],
            XP,
            AP
        };

        maTriangulation.creeFace(0, aretesAXP);

        // Triangle XPB
        Arete<int, Vecteur2D>* aretesXPB[3] =
        {
            aretesXB[i],
            PB,
            XP
        };

        maTriangulation.creeFace(0, aretesXPB);
    }

    // 13. Ameliorer les aretes opposees au nouveau point
    for (int i = 0; i < nombreFaces; i++)
    {
        ameliorer(aretesAX[i], P);
        ameliorer(aretesXB[i], P);
    }

    return true;
}

bool Triangulation::insererPoints(Vecteur2D* points, int nbPoints) {
    if (points == NULL || nbPoints <= 0) {
        cout << "Y'a pas de points" << endl;
        return false;
    }

    const double epsilon = 1e-9;

    int nombreInseres = 0;

    for (int i = 0; i < nbPoints; i++) {
        // Vérifier si le point existe déjà comme sommet
        bool dejaPresent = false;

        for (PElement<Sommet<Vecteur2D>>* l = maTriangulation.lSommets; l != NULL; l = l->s) {
            Vecteur2D s = l->v->info;

            if (std::abs(points[i].x - s.x) < epsilon &&std::abs(points[i].y - s.y) < epsilon) {
                dejaPresent = true;
                break;
            }
        }

        // Ne pas insérer deux fois le même sommet
        if (dejaPresent)
            continue;

        // Insérer le point
        if (!insererPoint(points[i])) {
            cout << "Erreur lors de l'insertion du point " << i << " : " << points[i] << endl;
            cout << "Points inseres avant erreur : " << nombreInseres << endl;
            return false;
        }
        nombreInseres++;
    }

    return true;
}

void Triangulation::ameliorer(Arete<int, Vecteur2D>* AB, Sommet<Vecteur2D>* P) {
    // 1. Recuperer les deux triangles qui touchent AB : ABP et ABC
    PElement<Face<int, int, Vecteur2D>>* liste = maTriangulation.facesAdjacentes(AB);

    if (PElement<Face<int, int, Vecteur2D>>::taille(liste) != 2) { // AB est au bord de la boite
        PElement<Face<int, int, Vecteur2D>>::efface1(liste);
        return;
    }

    Face<int, int, Vecteur2D>* face1 = liste->v;
    Face<int, int, Vecteur2D>* face2 = liste->s->v;
    PElement<Face<int, int, Vecteur2D>>::efface1(liste);

    // 2. Chercher C, le sommet de l'autre cote de AB
    Sommet<Vecteur2D>* A = AB->debut();
    Sommet<Vecteur2D>* B = AB->fin();
    Sommet<Vecteur2D>* C = NULL;

    for (int i = 0; i < 3; i++) {
        Sommet<Vecteur2D>* s1 = face1->contour[i].debut();
        Sommet<Vecteur2D>* s2 = face2->contour[i].debut();

        if (s1 != A && s1 != B && s1 != P) C = s1;
        if (s2 != A && s2 != B && s2 != P) C = s2;
    }

    // 3. A et B doivent etre de chaque cote de PC, sinon PC sort des deux triangles
    Vecteur2D PC = C->info - P->info;
    double coteA = Vecteur2D::det(PC, A->info - P->info);
    double coteB = Vecteur2D::det(PC, B->info - P->info);

    const double epsilon = 1e-9;
    bool opposes = (coteA > epsilon && coteB < -epsilon) || (coteA < -epsilon && coteB > epsilon);

    if (!opposes) return;

    // 4. On garde l'arete la plus courte
    Vecteur2D vecteurAB = B->info - A->info;

    if (PC.norme() >= vecteurAB.norme()) return;

    // 5. Remplacer les triangles ABP et ABC par APC et BPC
    Arete<int, Vecteur2D>* AP = maTriangulation.getAreteParSommets(A, P);
    Arete<int, Vecteur2D>* BP = maTriangulation.getAreteParSommets(B, P);
    Arete<int, Vecteur2D>* AC = maTriangulation.getAreteParSommets(A, C);
    Arete<int, Vecteur2D>* BC = maTriangulation.getAreteParSommets(B, C);

    maTriangulation.effaceFace(face1);
    maTriangulation.effaceFace(face2);
    maTriangulation.effaceAreteIsolee(AB);

    Arete<int, Vecteur2D>* aretePC = maTriangulation.creeArete(0, P, C);

    Arete<int, Vecteur2D>* aretesAPC[3] = {AP, aretePC, AC};
    maTriangulation.creeFace(0, aretesAPC);

    Arete<int, Vecteur2D>* aretesBPC[3] = {BP, aretePC, BC};
    maTriangulation.creeFace(0, aretesBPC);

    // 6. AC et BC sont maintenant opposees a P : on recommence avec elles
    ameliorer(AC, P);
    ameliorer(BC, P);
}

void Triangulation::nettoyer(Vecteur2D* contour, int nbContour) {
    // Un triangle est dehors si son centre est hors du contour
    auto estDehors = [contour, nbContour](const Face<int, int, Vecteur2D>* face) {
        Vecteur2D A = face->contour[0].debut()->info;
        Vecteur2D B = face->contour[1].debut()->info;
        Vecteur2D C = face->contour[2].debut()->info;
        Vecteur2D centre = (A + B + C) * (1.0 / 3);

        return !estDansContour(centre, contour, nbContour);
    };

    maTriangulation.effaceToutesFacesParCondition(estDehors);
    maTriangulation.effaceToutesAretesIsolees();
    maTriangulation.effaceTousSommetsIsoles();
}

bool Triangulation::trianguler(Vecteur2D* contour, int nbContour, Vecteur2D* nuage, int nbNuage) {
    int nbDedans;
    int nbN2;
    Vecteur2D* dedans = pointsDansContour(nuage, nbNuage, contour, nbContour, nbDedans);
    Vecteur2D* N2 = construireN2(dedans, nbDedans, contour, nbContour, nbN2);

    double xmin, xmax, ymin, ymax;
    minMax(N2, nbN2, xmin, xmax, ymin, ymax);

    // Boite un peu plus grande, pour que le contour ne la touche pas
    initialiserTriangulation(xmin - 1, xmax + 1, ymin - 1, ymax + 1);
    bool resultat = insererPoints(N2, nbN2);
    nettoyer(contour, nbContour);

    delete[] dedans;
    delete[] N2;

    return resultat;
}
