//
// Created by kaced on 28/12/2026.
//

#include <iostream>
#include <sstream>
#include <string>
#include <PElement.h>
#include <Lecture.h>
#include <Erreur.h>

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

int main()
{
    testPElement();
    testLecture();
    return 0;
}
