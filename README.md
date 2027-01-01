# Projet galerie d'art

Projet de synthèse M1 Informatique 2026-2027, en groupe de 5.

On place des gardiens dans un musée : on triangule l'intérieur du musée, puis on cherche une petite
couverture par sommets du graphe obtenu, avec 4 algorithmes d'approximation.

## Compiler

Il faut CMake (3.16 ou plus) et un compilateur C++17. Aucune bibliothèque à installer.

Avec CLion : ouvrir le dossier, puis choisir une cible en haut à droite et la lancer.

En ligne de commande, depuis la racine du projet :

    cmake -S . -B build
    cmake --build build

Sous Windows avec MinGW, ajouter `-G "MinGW Makefiles"` à la première commande.

Les exécutables sont créés à la racine. **Il faut les lancer depuis la racine**, car ils lisent le dossier `donnees`.
Sous Windows, remplacer `./galerie` par `.\galerie.exe`, etc.

## Lancer les expériences

    ./lanceExperiences          # tous les graphes, environ 1 minute, écrit resultats.csv
    ./lanceExperiences 32 16    # seulement les petits graphes
    pip install matplotlib
    python courbes.py           # écrit temps.png, rapport.png et tableau.csv

Les graphes viennent de la triangulation de 3 contours (`general`, `anglesdroits`, `circulaire`). On garde un
point du contour sur k (k = 32, 16, 8, 4, 2) pour changer la taille, et on tire 10 nuages de points par taille
(graines 1 à 10) : 150 graphes en tout.

Colonnes de `resultats.csv` :

| colonne | sens |
|---|---|
| contour, k, pas, graine | les paramètres du graphe |
| n, m | nombre de sommets et d'arêtes |
| algo | degre, couplage, arrondiPL, primalDual ou optimum |
| taille | nombre de gardiens |
| borne | borne inférieure de l'optimum (valeur du PL, somme des y du primal-dual), 0 s'il n'y en a pas |
| tempsPL | temps de résolution du programme linéaire seul, en secondes |
| temps | temps total de l'algorithme, en secondes |

L'optimum exact est calculé jusqu'à 90 sommets.

## Dessiner le musée

Lancer d'abord le serveur de dessin (Java), et le laisser ouvert :

    javac -encoding UTF-8 -d classes -sourcepath affichage affichage/serveur/ServeurDessin.java
    java -cp classes serveur.ServeurDessin

Puis, dans un autre terminal :

    ./galerie general degre

Premier argument : `general`, `anglesdroits` ou `circulaire`.
Deuxième argument : `degre`, `couplage`, `arrondiPL` ou `primalDual`.

`./demoAffichage` dessine la figure 1 du sujet et un contour avec son nuage de points.

## Lancer les tests

    ./testGraphe
    ./testTriangulation

Chaque ligne doit commencer par `OK`.

## Les dossiers

| dossier | contenu |
|---|---|
| `outils` | liste chaînée, vecteurs, lecture de fichiers, erreurs |
| `graphe` | `Graphe`, `BRep` et leurs éléments |
| `triangulation` | contour, nuage de points, triangulation incrémentale, amélioration locale |
| `couverture` | les 4 algorithmes, l'optimum exact et le simplexe |
| `experiences` | générateur de nuages, liste des algorithmes à comparer |
| `affichage` | client C++ et serveur de dessin Java |
| `donnees` | contours, nuages et graphe de la figure 1 |

## Les design patterns

| pattern | où |
|---|---|
| stratégie | `AlgoCouverture` : les 4 algorithmes et l'optimum exact ont la même interface |
| template method | `AlgoCouverture::execute` mesure et vérifie, chaque algorithme écrit seulement `resout` |
| chaîne de responsabilité | `ExpertCOR` (la couverture est-elle correcte ?), `ExpertDiagonale` (faut-il changer de diagonale ?), `GestionCOR` (serveur Java) |
| visiteur (version template) | `dessine(FENETRE &)` du graphe, visité par `Fenetre` |
| fabrique | `creeAlgorithmes` dans `Algorithmes.h` |
