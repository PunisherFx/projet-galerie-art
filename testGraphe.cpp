//
// Created by kaced on 28/12/2026.
//

#include <iostream>
#include <sstream>
#include <string>
#include <PElement.h>
#include <Lecture.h>
#include <Erreur.h>
#include <Sommet.h>
#include <Arete.h>
#include <Graphe.h>
#include <Vecteur2D.h>
#include <Nuage.h>
#include "experiences/Nuage.h"
#include <GloutonDegreMax.h>
#include <GloutonCouplage.h>
#include <Simplexe.h>
#include <ArrondiPL.h>
#include <PrimalDual.h>
#include <OptimumExact.h>
#include <cmath>
#include <filesystem>

using namespace std;

// affiche OK si le test est bon, ECHEC sinon
void verifie(const string & test, bool ok)
{
    if (ok) cout << "OK     " << test << endl;
    else    cout << "ECHEC  " << test << endl;
}

void testPElement()
{
    int a = 1, b = 2, c = 3;

    // on construit la liste 1 -> 2 -> 3 (on ajoute toujours au debut)
    PElement<int> * liste = NULL;
    liste = new PElement<int>(&c, liste);
    liste = new PElement<int>(&b, liste);
    liste = new PElement<int>(&a, liste);

    verifie("taille", PElement<int>::taille(liste) == 3);
    verifie("toString", PElement<int>::toString(liste, "(", ",", ")") == "(1,2,3)");
    verifie("appartient", PElement<int>::appartient(&b, liste));

    PElement<int>::retire(&b, liste);
    verifie("retire", PElement<int>::toString(liste, "(", ",", ")") == "(1,3)");
    verifie("b n'est plus dans la liste", !PElement<int>::appartient(&b, liste));

    PElement<int>::efface1(liste);
    verifie("efface1", liste == NULL && a == 1);

    // ici les valeurs sont creees avec new : on utilise efface2
    PElement<int> * liste2 = new PElement<int>(new int(5), NULL);
    PElement<int>::efface2(liste2);
    verifie("efface2", liste2 == NULL);
}

void testLecture()
{
    istringstream texte("nombre de sommets = 4");
    verifie("lisValeur", lisValeur<int>(texte) == 4);

    bool erreur = false;
    try
    {
        lisListe<int>("fichier_qui_n_existe_pas.txt");
    }
    catch (const Erreur &)
    {
        erreur = true;
    }
    verifie("fichier absent : une Erreur est lancee", erreur);
}
void testSommet()
{
    Sommet<int> s(4, 10); // clef = 4, info = 10

    verifie("sommet : clef et info", s.clef == 4 && s.info == 10);
    verifie("sommet : isole a la creation", s.occ == 0);
}

void testArete()
{
    Sommet<int> s1(0, 10), s2(1, 20), s3(2, 30);

    {
        Arete<string,int> a(3, "a", &s1, &s2);

        verifie("arete : extremites", a.debut() == &s1 && a.fin() == &s2);
        verifie("arete : occ des sommets", s1.occ == 1 && s2.occ == 1);
        verifie("arete : autreExtremite", a.autreExtremite(&s1) == &s2 && a.autreExtremite(&s2) == &s1);
        verifie("arete : estEgal dans les 2 sens", a.estEgal(&s1, &s2) && a.estEgal(&s2, &s1));
        verifie("arete : estEgal faux", !a.estEgal(&s1, &s3));
    } // ici l'arete est detruite

    verifie("arete detruite : occ revient a 0", s1.occ == 0 && s2.occ == 0);
}
void testGraphe()
{
    Graphe<string,int> g;
    Sommet<int> * s1 = g.creeSommet(10), * s2 = g.creeSommet(20), * s3 = g.creeSommet(30);
    Arete<string,int> * a = g.creeArete("a", s1, s2);
    g.creeArete("b", s2, s3);

    verifie("graphe : nombre de sommets et d'aretes", g.nombreSommets() == 3 && g.nombreAretes() == 2);
    verifie("graphe : ordre de creation", g.sommets()[0] == s1 && g.aretes()[0] == a);
    verifie("graphe : recherche par clef", g.getSommetParClef(s2->clef) == s2 && g.getSommetParClef(99) == NULL);
    verifie("graphe : recherche par sommets", g.getAreteParSommets(s2, s1) == a && g.getAreteParSommets(s1, s3) == NULL);

    PElement<Sommet<int>> * voisins = g.voisins(s2);
    verifie("graphe : voisins", PElement<Sommet<int>>::taille(voisins) == 2);
    PElement<Sommet<int>>::efface1(voisins);

    // un graphe ecrit puis relu doit etre identique
    stringstream fichier;
    fichier << g;
    Graphe<string,int> relu;
    fichier >> relu;
    verifie("graphe : ecriture puis lecture", (string)relu == (string)g);

    // s1 est encore relie a une arete : on n'a pas le droit de l'effacer
    bool erreur = false;
    try { g.effaceSommetIsole(s1); }
    catch (const Erreur &) { erreur = true; }
    verifie("graphe : effacement interdit d'un sommet relie", erreur);

    Graphe<string,int> copie(g);
    g.effaceAreteIsolee(a);
    g.effaceSommetIsole(s1);
    verifie("graphe : effacement", g.nombreSommets() == 2 && g.nombreAretes() == 1 && s1 == NULL);
    verifie("graphe : la copie n'a pas change", copie.nombreSommets() == 3 && copie.nombreAretes() == 2);
}
void testNuage()
{
    // un carre de cote 4, avec un point tous les 1 : 16 points
    vector<Vecteur2D> carre;
    for (int i = 0; i < 4; i++) carre.push_back(Vecteur2D(i, 0));
    for (int i = 0; i < 4; i++) carre.push_back(Vecteur2D(4, i));
    for (int i = 0; i < 4; i++) carre.push_back(Vecteur2D(4 - i, 4));
    for (int i = 0; i < 4; i++) carre.push_back(Vecteur2D(0, 4 - i));

    verifie("nuage : pas du contour", fabs(Nuage::calculePas(carre) - 1) < 1e-9);

    vector<Vecteur2D> simple = Nuage::simplifie(carre, 2);
    verifie("nuage : contour simplifie", simple.size() == 8 && fabs(Nuage::calculePas(simple) - 2) < 1e-9);

    vector<Vecteur2D> a = Nuage::cree(carre, 1, 5), b = Nuage::cree(carre, 1, 5), c = Nuage::cree(carre, 1, 6);
    verifie("nuage : meme graine, meme nuage", a.size() == b.size() && (a[0] - b[0]).norme() == 0);
    verifie("nuage : autre graine, autre nuage", (a[0] - c[0]).norme() > 1e-6);

    double distanceMin = 1000;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < i; j++) distanceMin = min(distanceMin, (a[i] - a[j]).norme());
    verifie("nuage : distance minimale = pas", fabs(distanceMin - 1) < 1e-9);

    Vecteur2D basGauche = a[0], hautDroit = a[0];
    for (const Vecteur2D & p : a) Vecteur2D::englobant(p, basGauche, hautDroit);
    verifie("nuage : recouvre le contour", basGauche.x <= 0 && basGauche.y <= 0 && hautDroit.x >= 4 && hautDroit.y >= 4);

    bool erreur = false;
    try { Nuage::simplifie(carre, 0); }
    catch (const Erreur &) { erreur = true; }
    verifie("nuage : k = 0 est refuse", erreur);
}
void testExperts()
{
    Graphe<int,int> graphe;
    auto * a = graphe.creeSommet(1);
    auto * b = graphe.creeSommet(2);
    graphe.creeArete(1, a, b);
    Sommet<int> autre(a->clef, a->info);

    auto valide = [&graphe](const vector<Sommet<int> *> & couverture)
    {
        try { AlgoCouverture<int,int>::verifie(graphe, couverture); }
        catch (const Erreur &) { return false; }
        return true;
    };

    verifie("experts : couverture valide", valide({a}));
    verifie("experts : sommet en double", !valide({a, a}));
    verifie("experts : sommet hors du graphe", !valide({a, &autre}));
    verifie("experts : arete non couverte", !valide({}));
}

vector<int> numerosFigure(const AlgoCouverture<int,int> & algo, const Graphe<int,int> & graphe)
{
    auto couverture = algo.calcule(graphe);
    algo.verifie(graphe, couverture);
    vector<int> numeros;
    for (auto * s : couverture) numeros.push_back(s->info);
    return numeros;
}

void testGloutons()
{
    Graphe<int,int> graphe;
    GloutonDegreMax<int,int> degre;
    GloutonCouplage<int,int> couplage;
    verifie("gloutons : graphe vide", degre.calcule(graphe).empty() && couplage.calcule(graphe).empty());

    // On cree les feuilles avant le centre pour tester le choix du degre maximum.
    auto * a = graphe.creeSommet(1, 10);
    auto * b = graphe.creeSommet(2, 20);
    auto * centre = graphe.creeSommet(3, 30);
    graphe.creeSommet(4, 40);
    graphe.creeArete(1, a, centre);
    graphe.creeArete(1, b, centre);
    verifie("degre max : centre seul", degre.calcule(graphe) == vector<Sommet<int> *>{centre});
    verifie("couplage : premiere arete", couplage.calcule(graphe) == vector<Sommet<int> *>{a, centre});

    ifstream fichier(filesystem::path(__FILE__).parent_path() / "donnees/graphe_figure1.txt");
    Erreur::lanceSi(!fichier, "impossible de lire le graphe de la figure 1");
    fichier >> graphe;
    string avant = graphe;
    verifie("figure 1 : degre max", numerosFigure(degre, graphe) == vector<int>{6, 7, 1, 3, 8, 9, 10});
    verifie("figure 1 : couplage", numerosFigure(couplage, graphe) == vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
    verifie("gloutons : graphe intact", (string)graphe == avant);

}
    void testSimplexe()
{
    // Maximiser 3x + 2y
    // x + y <= 4
    // x <= 2
    // y <= 3

    vector<vector<double>> A = {
        {1, 1},
        {1, 0},
        {0, 1}
    };

    vector<double> b = {4, 2, 3};
    vector<double> c = {3, 2};

    auto resultat = Simplexe::resoudre(A, b, c);

    verifie("simplexe : statut optimal",
        resultat.statut == Simplexe::Statut::OPTIMAL);

    verifie("simplexe : valeur optimale",
        fabs(resultat.valeur - 10.0) < 1e-9);

    // Dual : minimiser 4a + 2b + 3c avec a + b >= 3 et a + c >= 2. Optimum : a = 2, b = 1, c = 0.
    verifie("simplexe : solution duale",
        resultat.duale.size() == 3 &&
        fabs(resultat.duale[0] - 2.0) < 1e-9 &&
        fabs(resultat.duale[1] - 1.0) < 1e-9 &&
        fabs(resultat.duale[2]) < 1e-9);

    verifie("simplexe : solution optimale",
        resultat.solution.size() == 2 &&
        fabs(resultat.solution[0] - 2.0) < 1e-9 &&
        fabs(resultat.solution[1] - 2.0) < 1e-9);

    // Probleme infaisable : x <= 1 et x >= 2.
    auto infaisable = Simplexe::resoudre(
        {{1}, {-1}},
        {1, -2},
        {1}
    );

    verifie("simplexe : probleme infaisable",
        infaisable.statut == Simplexe::Statut::INFAISABLE);

    // Probleme non borne : maximiser x avec x >= 1.
    auto nonBorne = Simplexe::resoudre(
        {{-1}},
        {-1},
        {1}
    );

    verifie("simplexe : probleme non borne",
        nonBorne.statut == Simplexe::Statut::NON_BORNE);

    // Relaxation lineaire d'un triangle.
    auto triangle = Simplexe::resoudre(
        {{-1, -1, 0}, {0, -1, -1}, {-1, 0, -1}},
        {-1, -1, -1},
        {-1, -1, -1}
    );

    verifie("simplexe : relaxation du triangle",
        triangle.statut == Simplexe::Statut::OPTIMAL &&
        fabs(triangle.valeur + 1.5) < 1e-9);
}

void testProgrammationLineaire()
{
    Graphe<int,int> graphe;

    ArrondiPL<int,int> arrondi;
    PrimalDual<int,int> primalDual;
    OptimumExact<int,int> exact;

    // Cas 1 : graphe vide.
    verifie("arrondi PL : graphe vide",
        arrondi.calcule(graphe).empty());

    verifie("primal dual : graphe vide",
        primalDual.calcule(graphe).empty());

    verifie("optimum exact : graphe vide",
        exact.calcule(graphe).empty());

    // Cas 2 : graphe triangulaire.
    auto * a = graphe.creeSommet(1);
    auto * b = graphe.creeSommet(2);
    auto * c = graphe.creeSommet(3);

    graphe.creeArete(1, a, b);
    graphe.creeArete(1, b, c);
    graphe.creeArete(1, c, a);

    string avant = graphe;

    auto couverturePL = numerosFigure(arrondi, graphe);
    auto couverturePD = numerosFigure(primalDual, graphe);
    auto couvertureExacte = numerosFigure(exact, graphe);

    verifie("arrondi PL : triangle",
        couverturePL.size() == 3);

    verifie("primal dual : triangle",
        couverturePD.size() == 2);

    verifie("bornes inferieures : triangle",
        fabs(arrondi.borne - 1.5) < 1e-9 && fabs(primalDual.borne - 1.0) < 1e-9);

    verifie("optimum exact : triangle",
        couvertureExacte.size() == 2);

    verifie("programmation lineaire : graphe intact",
        (string)graphe == avant);

    // Cas 3 : graphe en etoile.
    Graphe<int,int> etoile;

    auto * centre = etoile.creeSommet(1);

    for (int i = 2; i <= 5; ++i)
    {
        auto * feuille = etoile.creeSommet(i);
        etoile.creeArete(1, centre, feuille);
    }

    verifie("arrondi PL : etoile",
        numerosFigure(arrondi, etoile) == vector<int>{1});

    verifie("primal dual : etoile",
        numerosFigure(primalDual, etoile).size() == 2);

    verifie("optimum exact : etoile",
        numerosFigure(exact, etoile) == vector<int>{1});

    // Cas 4 : le glouton peut etre sous-optimal.
    Graphe<int,int> chemin;

    auto * milieu = chemin.creeSommet(3);
    auto * s1 = chemin.creeSommet(1);
    auto * s2 = chemin.creeSommet(2);
    auto * s4 = chemin.creeSommet(4);
    auto * s5 = chemin.creeSommet(5);

    chemin.creeArete(1, s1, s2);
    chemin.creeArete(1, s2, milieu);
    chemin.creeArete(1, milieu, s4);
    chemin.creeArete(1, s4, s5);

    verifie("optimum exact : chemin de 5 sommets",
        numerosFigure(exact, chemin).size() == 2);
}


int main()
{
    testPElement();
    testLecture();
    testSommet();
    testArete();
    testGraphe();
    testNuage();
    testExperts();
    testGloutons();

    testSimplexe();
    testProgrammationLineaire();

    return 0;
}
