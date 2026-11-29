#include "Item.h"
#include "Joueur.h"

Item::Item(string nom, string type, int valeur, int quantite)
{
    this->nom = nom;
    this->type = type;
    this->valeur = valeur;
    this->quantite = quantite;
}

bool Item::utiliser(Joueur* joueur)
{
    if (joueur == 0 || quantite <= 0)
    {
        return false;
    }

    if (type == "HEAL")
    {
        joueur->soigner(valeur);
        quantite--;
        return true;
    }

    return false;
}

string Item::getNom() const
{
    return nom;
}

string Item::getType() const
{
    return type;
}

int Item::getValeur() const
{
    return valeur;
}

int Item::getQuantite() const
{
    return quantite;
}

void Item::setQuantite(int nouvelleQuantite)
{
    if (nouvelleQuantite < 0)
    {
        quantite = 0;
    }
    else
    {
        quantite = nouvelleQuantite;
    }
}

string Item::getDescription() const
{
    if (type == "HEAL")
    {
        return "Soigne " + to_string(valeur) + " HP";
    }

    return "Type inconnu";
}
