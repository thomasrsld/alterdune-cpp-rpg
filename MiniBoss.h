#ifndef MINIBOSS_H
#define MINIBOSS_H

#include "Monstre.h"

class MiniBoss : public Monstre
{
public:
    MiniBoss(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds);

    string getCategorie() const override;
    int getNbActionsACT() const override;
};

#endif
