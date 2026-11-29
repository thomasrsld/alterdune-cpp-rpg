#include <iostream>
#include <random>
#include "Combat.h"

using namespace std;

Combat::Combat(Joueur* joueur, Monstre* monstre, CatalogueACT* catalogueACT)
{
    this->joueur = joueur;
    this->monstre = monstre;
    this->catalogueACT = catalogueACT;
    termine = false;
    resultat = "";
}

string Combat::lancerCombat()
{
    monstre->resetCombat();

    cout << endl << "Un combat commence contre " << monstre->getNom() << " !" << endl;

    while (!termine && joueur->estVivant() && monstre->estVivant())
    {
        cout << endl;
        joueur->afficherInfos();
        monstre->afficherInfos();

        tourJoueur();

        if (!termine && monstre->estVivant())
        {
            tourMonstre();
        }
    }

    if (!joueur->estVivant())
    {
        resultat = "DEFAITE";
        termine = true;
        cout << "Vous avez perdu le combat." << endl;
    }

    return resultat;
}

void Combat::tourJoueur()
{
    int choix;

    cout << endl << "Que voulez-vous faire ?" << endl;
    cout << "1. FIGHT" << endl;
    cout << "2. ACT" << endl;
    cout << "3. ITEM" << endl;
    cout << "4. MERCY" << endl;
    cout << "Choix : ";
    cin >> choix;

    if (!cin)
    {
        cin.clear();
        string ligne;
        getline(cin, ligne);
        cout << "Choix invalide." << endl;
        return;
    }

    if (choix == 1)
    {
        actionFight();
    }
    else if (choix == 2)
    {
        vector<string> ids = monstre->getActionsIds();
        catalogueACT->afficherActions(ids);

        int choixAct;
        cout << "Choix ACT : ";
        cin >> choixAct;

        if (!cin || choixAct < 1 || choixAct > (int)ids.size())
        {
            cin.clear();
            string ligne;
            getline(cin, ligne);
            cout << "Action invalide." << endl;
            return;
        }

        actionACT(ids[choixAct - 1]);
    }
    else if (choix == 3)
    {
        joueur->afficherInventaire();

        int choixItem;
        cout << "Choix ITEM : ";
        cin >> choixItem;

        actionItem(choixItem - 1);
    }
    else if (choix == 4)
    {
        actionMercy();
    }
    else
    {
        cout << "Choix invalide." << endl;
    }
}

void Combat::tourMonstre()
{
    cout << endl << monstre->getNom() << " attaque !" << endl;

    int degats = calculerDegats(joueur);

    if (degats == 0)
    {
        cout << "L'attaque rate." << endl;
    }
    else
    {
        joueur->subirDegats(degats);
        cout << "Vous perdez " << degats << " HP." << endl;
    }
}

void Combat::actionFight()
{
    cout << endl << "Vous attaquez " << monstre->getNom() << " !" << endl;

    int degats = calculerDegats(monstre);

    if (degats == 0)
    {
        cout << "Votre attaque rate." << endl;
        return;
    }

    monstre->subirDegats(degats);
    cout << "Vous infligez " << degats << " degats." << endl;

    if (!monstre->estVivant())
    {
        resultat = "TUE";
        termine = true;
        cout << monstre->getNom() << " est vaincu." << endl;
    }
}

void Combat::actionACT(string id)
{
    ActionACT* action = catalogueACT->chercherAction(id);

    if (action == 0)
    {
        cout << "Cette action ACT n'existe pas dans le catalogue." << endl;
        return;
    }

    action->appliquer(monstre);
}

void Combat::actionItem(int index)
{
    joueur->utiliserItem(index);
}

void Combat::actionMercy()
{
    if (monstre->peutEtreEpargne())
    {
        resultat = "EPARGNE";
        termine = true;
        cout << "Vous epargnez " << monstre->getNom() << "." << endl;
    }
    else
    {
        cout << "Mercy insuffisante pour epargner ce monstre." << endl;
    }
}

int Combat::calculerDegats(Personnage* cible)
{
    static random_device rd;
    static mt19937 generateur(rd());

    uniform_int_distribution<int> distribution(0, cible->getHpMax());
    return distribution(generateur);
}
