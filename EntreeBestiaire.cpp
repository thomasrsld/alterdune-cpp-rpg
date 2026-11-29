#include <iostream>
#include "EntreeBestiaire.h"

using namespace std;

EntreeBestiaire::EntreeBestiaire(Monstre* monstre, string resultat)
{
    if (monstre != 0)
    {
        nom = monstre->getNom();
        categorie = monstre->getCategorie();
        hpMax = monstre->getHpMax();
        atk = monstre->getAtk();
        def = monstre->getDef();
    }
    else
    {
        nom = "Inconnu";
        categorie = "Inconnue";
        hpMax = 0;
        atk = 0;
        def = 0;
    }

    this->resultat = resultat;
}

void EntreeBestiaire::afficher() const
{
    cout << nom << " [" << categorie << "] "
         << "HP max: " << hpMax
         << " | ATK: " << atk
         << " | DEF: " << def
         << " | Resultat: " << resultat << endl;
}
