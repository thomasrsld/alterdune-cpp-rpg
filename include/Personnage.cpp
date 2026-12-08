#include "Personnage.h"

Personnage::Personnage(string nom, int hpMax, int atk, int def)
{
    this->nom = nom;
    this->hpMax = hpMax;
    this->hp = hpMax;
    this->atk = atk;
    this->def = def;
}

Personnage::~Personnage()
{
}

void Personnage::subirDegats(int degats)
{
    hp -= degats;

    if (hp < 0)
    {
        hp = 0;
    }
}

void Personnage::soigner(int valeur)
{
    hp += valeur;

    if (hp > hpMax)
    {
        hp = hpMax;
    }
}

bool Personnage::estVivant() const
{
    return hp > 0;
}

string Personnage::getNom() const
{
    return nom;
}

int Personnage::getHp() const
{
    return hp;
}

int Personnage::getHpMax() const
{
    return hpMax;
}

int Personnage::getAtk() const
{
    return atk;
}

int Personnage::getDef() const
{
    return def;
}
