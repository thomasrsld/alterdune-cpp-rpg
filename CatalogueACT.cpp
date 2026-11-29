#include <iostream>
#include "CatalogueACT.h"

using namespace std;

void CatalogueACT::initialiserCatalogue()
{
    actions.clear();

    actions.push_back(ActionACT("COMPLIMENT", "Vous complimentez le monstre. Il semble touche.", 25));
    actions.push_back(ActionACT("DISCUSS", "Vous discutez calmement avec le monstre.", 20));
    actions.push_back(ActionACT("OBSERVE", "Vous observez ses mouvements et baissez la tension.", 15));
    actions.push_back(ActionACT("PET", "Vous tentez une approche douce. Le monstre se detend.", 30));
    actions.push_back(ActionACT("OFFER_SNACK", "Vous proposez un snack imaginaire. C'est etonnamment efficace.", 25));
    actions.push_back(ActionACT("REASON", "Vous expliquez que le combat n'est pas obligatoire.", 20));
    actions.push_back(ActionACT("DANCE", "Vous dansez maladroitement. Le monstre hesite a attaquer.", 15));
    actions.push_back(ActionACT("JOKE", "Vous racontez une blague. Le monstre sourit presque.", 20));
    actions.push_back(ActionACT("INSULT", "Vous insultez le monstre. Il se vexe fortement.", -20));
    actions.push_back(ActionACT("THREATEN", "Vous menacez le monstre. Il devient plus agressif.", -30));
}

ActionACT* CatalogueACT::chercherAction(string id)
{
    for (int i = 0; i < (int)actions.size(); i++)
    {
        if (actions[i].getId() == id)
        {
            return &actions[i];
        }
    }

    return 0;
}

void CatalogueACT::afficherActions(vector<string> ids)
{
    cout << endl << "Actions ACT disponibles :" << endl;

    for (int i = 0; i < (int)ids.size(); i++)
    {
        ActionACT* action = chercherAction(ids[i]);

        cout << i + 1 << ". ";

        if (action != 0)
        {
            action->afficher();
        }
        else
        {
            cout << ids[i] << " (action inconnue)" << endl;
        }
    }
}
