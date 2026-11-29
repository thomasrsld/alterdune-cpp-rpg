#include "Boss.h"

Boss::Boss(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds)
    : Monstre(nom, hpMax, atk, def, mercyGoal, actionsIds)
{
}

string Boss::getCategorie() const
{
    return "BOSS";
}

int Boss::getNbActionsACT() const
{
    return 4;
}
