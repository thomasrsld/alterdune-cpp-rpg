#ifndef BESTIAIRE_H
#define BESTIAIRE_H

#include <vector>
#include <string>
#include "EntreeBestiaire.h"
#include "Monstre.h"

using namespace std;

class Bestiaire
{
private:
    vector<EntreeBestiaire> entrees;

public:
    void ajouter(Monstre* monstre, string resultat);
    void afficher() const;
};

#endif
