#ifndef JOUEUR_H
#define JOUEUR_H

#include <vector>
#include <string>
#include "Personnage.h"
#include "Item.h"

using namespace std;

class Joueur : public Personnage
{
private:
    vector<Item> inventaire;
    int nbVictoires;
    int nbTues;
    int nbEpargnes;

public:
    Joueur(string nom);

    void ajouterItem(Item item);
    bool utiliserItem(int index);
    void ajouterVictoire(string resultat);

    void afficherInventaire() const;
    void afficherStats() const;
    void afficherInfos() const override;

    int getNbVictoires() const;
    int getNbTues() const;
    int getNbEpargnes() const;
    vector<Item>& getInventaire();
};

#endif
