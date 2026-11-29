#ifndef ENTREEBESTIAIRE_H
#define ENTREEBESTIAIRE_H

#include <string>
#include "Monstre.h"

using namespace std;

class EntreeBestiaire
{
private:
    string nom;
    string categorie;
    int hpMax;
    int atk;
    int def;
    string resultat;

public:
    EntreeBestiaire(Monstre* monstre, string resultat);
    void afficher() const;
};

#endif
