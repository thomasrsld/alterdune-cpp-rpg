#ifndef ACTIONACT_H
#define ACTIONACT_H

#include <string>

using namespace std;

class Monstre;

class ActionACT
{
private:
    string id;
    string texte;
    int impactMercy;

public:
    ActionACT(string id, string texte, int impactMercy);

    void appliquer(Monstre* monstre);
    void afficher() const;

    string getId() const;
    string getTexte() const;
    int getImpactMercy() const;
};

#endif
