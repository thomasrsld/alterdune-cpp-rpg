#ifndef MONSTRE_H
#define MONSTRE_H

#include <vector>
#include <string>
#include "Personnage.h"

using namespace std;

class Monstre : public Personnage
{
private:
    int mercy;
    int mercyGoal;
    vector<string> actionsIds;

public:
    Monstre(string nom, int hpMax, int atk, int def, int mercyGoal, vector<string> actionsIds);
    virtual ~Monstre();

    void modifierMercy(int delta);
    bool peutEtreEpargne() const;
    int getMercy() const;
    int getMercyGoal() const;
    vector<string> getActionsIds() const;

    virtual string getCategorie() const = 0;
    virtual int getNbActionsACT() const = 0;

    void resetCombat();
    void afficherInfos() const override;
};

#endif
