#include <iostream>
#include "Jeu.h"

using namespace std;

int main()
{
    Jeu jeu;

    if (!jeu.initialiser())
    {
        cout << "Impossible de demarrer le jeu." << endl;
        return 1;
    }

    jeu.afficherMenu();
    return 0;
}
