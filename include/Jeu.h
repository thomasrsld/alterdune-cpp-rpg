#ifndef JEU_H
#define JEU_H

#include <vector>
#include <string>
#include "Joueur.h"
#include "Monstre.h"
#include "CatalogueACT.h"
#include "Bestiaire.h"

using namespace std;

class Jeu
{
private:
    Joueur joueur;
    vector<Monstre*> monstresDisponibles;
    CatalogueACT catalogueACT;
    Bestiaire bestiaire;
    bool partieTerminee;

public:
    Jeu();
    ~Jeu();

    bool initialiser();
    void afficherMenu();
    void demarrerCombat();
    void afficherStats();
    void afficherItems();
    void afficherBestiaire();
    bool verifierFin();
    void afficherFin();
    Monstre* choisirMonstreAleatoire();
    void chargerItems(string fichier);
    void chargerMonstres(string fichier);
};

#endif
