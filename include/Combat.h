#ifndef COMBAT_H
#define COMBAT_H

#include <string>
#include "Joueur.h"
#include "Monstre.h"
#include "CatalogueACT.h"

using namespace std;

class Combat
{
private:
    Joueur* joueur;
    Monstre* monstre;
    CatalogueACT* catalogueACT;
    bool termine;
    string resultat;

public:
    Combat(Joueur* joueur, Monstre* monstre, CatalogueACT* catalogueACT);

    string lancerCombat();
    void tourJoueur();
    void tourMonstre();
    void actionFight();
    void actionACT(string id);
    void actionItem(int index);
    void actionMercy();
    int calculerDegats(Personnage* cible);
};

#endif
