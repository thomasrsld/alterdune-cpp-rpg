#include "MonstreNormal.h"

MonstreNormal::MonstreNormal(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds)
    : Monstre(nom, hpMax, atk, def, mercyGoal, actionsIds)
{
}

string MonstreNormal::getCategorie() const
{
    return "NORMAL";
}

int MonstreNormal::getNbActionsACT() const
{
    return 2;
}
