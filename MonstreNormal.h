#ifndef MONSTRENORMAL_H
#define MONSTRENORMAL_H

#include "Monstre.h"

class MonstreNormal : public Monstre
{
public:
    MonstreNormal(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds);

    string getCategorie() const override;
    int getNbActionsACT() const override;
};

#endif
