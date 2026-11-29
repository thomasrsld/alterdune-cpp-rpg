#include <iostream>
#include "ActionACT.h"
#include "Monstre.h"

using namespace std;

ActionACT::ActionACT(string id, string texte, int impactMercy)
{
    this->id = id;
    this->texte = texte;
    this->impactMercy = impactMercy;
}

void ActionACT::appliquer(Monstre* monstre)
{
    if (monstre == 0)
    {
        return;
    }

    cout << texte << endl;
    monstre->modifierMercy(impactMercy);
    cout << "Mercy : " << monstre->getMercy() << "/" << monstre->getMercyGoal() << endl;
}

void ActionACT::afficher() const
{
    cout << id << " (" << impactMercy << " Mercy)" << endl;
}

string ActionACT::getId() const
{
    return id;
}

string ActionACT::getTexte() const
{
    return texte;
}

int ActionACT::getImpactMercy() const
{
    return impactMercy;
}
