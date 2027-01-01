# Projet galerie d'art

Projet de synthèse M1 Informatique 2026-2027, en groupe de 5.

Avant de commencer, lisez les règles : [CONTRIBUTING.md](CONTRIBUTING.md).

## Compiler

Il faut CMake (3.16 ou plus) et un compilateur C++17. Aucune bibliothèque à installer.

Avec CLion : ouvrir le dossier, choisir une cible en haut à droite et la lancer.

En ligne de commande, depuis la racine du projet (sous Windows avec MinGW, ajouter `-G "MinGW Makefiles"` à la première ligne) :

    cmake -S . -B build
    cmake --build build

Les exécutables sont créés à la racine et se lancent depuis la racine, car ils lisent le dossier `donnees`.

## Lancer

Les tests (chaque ligne doit commencer par `OK`) :

    ./testGraphe

Les expériences (moins d'une minute), puis les courbes :

    ./lanceExperiences
    pip install matplotlib
    python courbes.py

`lanceExperiences` écrit `resultats.csv` : 3 contours, 5 tailles et 10 graines par taille, donc 150 graphes.
L'optimum exact est calculé jusqu'à 90 sommets. Les temps sont en secondes, `tempsPL` est le temps du programme
linéaire seul, et `borne` est une borne inférieure de l'optimum (0 si l'algorithme n'en donne pas).

Le dessin du musée : lancer d'abord le serveur Java et le laisser ouvert,

    javac -encoding UTF-8 -d classes -sourcepath affichage affichage/serveur/ServeurDessin.java
    java -cp classes serveur.ServeurDessin

puis, dans un autre terminal :

    ./galerie general degre

Musées : `general`, `anglesdroits`, `circulaire`. Algorithmes : `degre`, `couplage`, `arrondiPL`, `primalDual`.
