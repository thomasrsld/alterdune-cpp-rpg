#include "MiniBoss.h"

MiniBoss::MiniBoss(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds)
    : Monstre(nom, hpMax, atk, def, mercyGoal, actionsIds)
{
}

string MiniBoss::getCategorie() const
{
    return "MINIBOSS";
}

int MiniBoss::getNbActionsACT() const
{
    return 3;
}
