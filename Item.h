#ifndef ITEM_H
#define ITEM_H

#include <string>

using namespace std;

class Joueur;

class Item
{
private:
    string nom;
    string type;
    int valeur;
    int quantite;

public:
    Item(string nom, string type, int valeur, int quantite);

    bool utiliser(Joueur* joueur);

    string getNom() const;
    string getType() const;
    int getValeur() const;
    int getQuantite() const;
    void setQuantite(int nouvelleQuantite);
    string getDescription() const;
};

#endif
