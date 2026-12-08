#include <iostream>
#include "Monstre.h"

using namespace std;

Monstre::Monstre(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds)
    : Personnage(nom, hpMax, atk, def)
{
    this->mercy = 0;
    this->mercyGoal = mercyGoal;
    this->actionsIds = actionsIds;
}

Monstre::~Monstre()
{
}

void Monstre::modifierMercy(int delta)
{
    mercy += delta;

    if (mercy < 0)
    {
        mercy = 0;
    }

    if (mercy > mercyGoal)
    {
        mercy = mercyGoal;
    }
}

bool Monstre::peutEtreEpargne() const
{
    return mercy >= mercyGoal;
}

int Monstre::getMercy() const
{
    return mercy;
}

int Monstre::getMercyGoal() const
{
    return mercyGoal;
}

vector<string> Monstre::getActionsIds() const
{
    return actionsIds;
}

void Monstre::resetCombat()
{
    hp = hpMax;
    mercy = 0;
}

void Monstre::afficherInfos() const
{
    cout << nom << " [" << getCategorie() << "]" << endl;
    cout << "HP : " << hp << "/" << hpMax
         << " | ATK : " << atk
         << " | DEF : " << def
         << " | Mercy : " << mercy << "/" << mercyGoal << endl;
}
