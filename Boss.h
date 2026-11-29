#ifndef BOSS_H
#define BOSS_H

#include "Monstre.h"

class Boss : public Monstre
{
public:
    Boss(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds);

    string getCategorie() const override;
    int getNbActionsACT() const override;
};

#endif
