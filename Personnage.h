#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <string>

using namespace std;

class Personnage
{
protected:
    string nom;
    int hp;
    int hpMax;
    int atk;
    int def;

public:
    Personnage(string nom, int hpMax, int atk, int def);
    virtual ~Personnage();

    void subirDegats(int degats);
    void soigner(int valeur);
    bool estVivant() const;

    string getNom() const;
    int getHp() const;
    int getHpMax() const;
    int getAtk() const;
    int getDef() const;

    virtual void afficherInfos() const = 0;
};

#endif
