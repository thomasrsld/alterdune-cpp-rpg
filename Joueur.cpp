#include <iostream>
#include "Joueur.h"

using namespace std;

Joueur::Joueur(string nom) : Personnage(nom, 100, 10, 5)
{
    nbVictoires = 0;
    nbTues = 0;
    nbEpargnes = 0;
}

void Joueur::ajouterItem(Item item)
{
    inventaire.push_back(item);
}

bool Joueur::utiliserItem(int index)
{
    if (index < 0 || index >= (int)inventaire.size())
    {
        cout << "Index d'item invalide." << endl;
        return false;
    }

    bool utilise = inventaire[index].utiliser(this);

    if (utilise)
    {
        cout << inventaire[index].getNom() << " utilise." << endl;
    }
    else
    {
        cout << "Cet item ne peut pas etre utilise." << endl;
    }

    return utilise;
}

void Joueur::ajouterVictoire(string resultat)
{
    nbVictoires++;

    if (resultat == "TUE")
    {
        nbTues++;
    }
    else if (resultat == "EPARGNE")
    {
        nbEpargnes++;
    }
}

void Joueur::afficherInventaire() const
{
    cout << endl << "Inventaire :" << endl;

    if (inventaire.empty())
    {
        cout << "Aucun item." << endl;
        return;
    }

    for (int i = 0; i < (int)inventaire.size(); i++)
    {
        cout << i + 1 << ". " << inventaire[i].getNom()
             << " x" << inventaire[i].getQuantite()
             << " - " << inventaire[i].getDescription() << endl;
    }
}

void Joueur::afficherStats() const
{
    cout << endl << "Statistiques du joueur" << endl;
    cout << "Nom : " << nom << endl;
    cout << "HP : " << hp << "/" << hpMax << endl;
    cout << "Monstres tues : " << nbTues << endl;
    cout << "Monstres epargnes : " << nbEpargnes << endl;
    cout << "Victoires : " << nbVictoires << "/10" << endl;
}

void Joueur::afficherInfos() const
{
    afficherStats();
}

int Joueur::getNbVictoires() const
{
    return nbVictoires;
}

int Joueur::getNbTues() const
{
    return nbTues;
}

int Joueur::getNbEpargnes() const
{
    return nbEpargnes;
}

vector<Item>& Joueur::getInventaire()
{
    return inventaire;
}
