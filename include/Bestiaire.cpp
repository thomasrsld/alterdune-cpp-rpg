#include <iostream>
#include "Bestiaire.h"

using namespace std;

void Bestiaire::ajouter(Monstre* monstre, string resultat)
{
    entrees.push_back(EntreeBestiaire(monstre, resultat));
}

void Bestiaire::afficher() const
{
    cout << endl << "Bestiaire" << endl;

    if (entrees.empty())
    {
        cout << "Aucun monstre vaincu pour le moment." << endl;
        return;
    }

    for (int i = 0; i < (int)entrees.size(); i++)
    {
        cout << i + 1 << ". ";
        entrees[i].afficher();
    }
}
