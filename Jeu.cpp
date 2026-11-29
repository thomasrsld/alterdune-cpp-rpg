#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <stdexcept>
#include "Jeu.h"
#include "Combat.h"
#include "MonstreNormal.h"
#include "MiniBoss.h"
#include "Boss.h"

using namespace std;

static string nettoyer(string texte)
{
    while (!texte.empty() && (texte[0] == ' ' || texte[0] == '\t'))
    {
        texte.erase(0, 1);
    }

    while (!texte.empty() && (texte[texte.size() - 1] == ' ' || texte[texte.size() - 1] == '\t' || texte[texte.size() - 1] == '\r'))
    {
        texte.erase(texte.size() - 1, 1);
    }

    return texte;
}

static vector<string> decouperCSV(string ligne)
{
    vector<string> champs;
    string champ;
    stringstream ss(ligne);

    while (getline(ss, champ, ';'))
    {
        champs.push_back(nettoyer(champ));
    }

    return champs;
}

Jeu::Jeu() : joueur("Joueur")
{
    partieTerminee = false;
}

Jeu::~Jeu()
{
    for (int i = 0; i < (int)monstresDisponibles.size(); i++)
    {
        delete monstresDisponibles[i];
    }
}

bool Jeu::initialiser()
{
    string nomJoueur;

    cout << "Bienvenue dans ALTERDUNE !" << endl;
    cout << "Nom du joueur : ";
    getline(cin, nomJoueur);

    if (nomJoueur.empty())
    {
        nomJoueur = "Joueur";
    }

    joueur = Joueur(nomJoueur);
    catalogueACT.initialiserCatalogue();

    try
    {
        chargerItems("items.csv");
        chargerMonstres("monsters.csv");
    }
    catch (runtime_error& erreur)
    {
        cout << "Erreur : " << erreur.what() << endl;
        return false;
    }

    cout << endl << "Partie initialisee." << endl;
    joueur.afficherInfos();
    joueur.afficherInventaire();
    return true;
}

void Jeu::afficherMenu()
{
    while (!partieTerminee)
    {
        int choix;

        cout << endl << "===== ALTERDUNE =====" << endl;
        cout << "1. Bestiaire" << endl;
        cout << "2. Demarrer un combat" << endl;
        cout << "3. Statistiques du personnage" << endl;
        cout << "4. Items" << endl;
        cout << "5. Quitter" << endl;
        cout << "Choix : ";
        cin >> choix;

        if (!cin)
        {
            cin.clear();
            string ligne;
            getline(cin, ligne);
            cout << "Choix invalide." << endl;
            continue;
        }

        if (choix == 1)
        {
            afficherBestiaire();
        }
        else if (choix == 2)
        {
            demarrerCombat();
        }
        else if (choix == 3)
        {
            afficherStats();
        }
        else if (choix == 4)
        {
            afficherItems();
        }
        else if (choix == 5)
        {
            partieTerminee = true;
            cout << "Au revoir." << endl;
        }
        else
        {
            cout << "Choix invalide." << endl;
        }
    }
}

void Jeu::demarrerCombat()
{
    Monstre* monstre = choisirMonstreAleatoire();

    if (monstre == 0)
    {
        cout << "Aucun monstre disponible." << endl;
        return;
    }

    Combat combat(&joueur, monstre, &catalogueACT);
    string resultat = combat.lancerCombat();

    if (resultat == "TUE" || resultat == "EPARGNE")
    {
        joueur.ajouterVictoire(resultat);
        bestiaire.ajouter(monstre, resultat);
        cout << "Victoire ajoutee : " << resultat << endl;
    }
    else if (resultat == "DEFAITE")
    {
        partieTerminee = true;
    }

    if (verifierFin())
    {
        partieTerminee = true;
        afficherFin();
    }
}

void Jeu::afficherStats()
{
    joueur.afficherStats();
}

void Jeu::afficherItems()
{
    joueur.afficherInventaire();

    if (joueur.getInventaire().empty())
    {
        return;
    }

    int choix;
    cout << "Utiliser un item hors combat ? (0 pour annuler) : ";
    cin >> choix;

    if (!cin)
    {
        cin.clear();
        string ligne;
        getline(cin, ligne);
        cout << "Choix invalide." << endl;
        return;
    }

    if (choix > 0)
    {
        joueur.utiliserItem(choix - 1);
    }
}

void Jeu::afficherBestiaire()
{
    bestiaire.afficher();
}

bool Jeu::verifierFin()
{
    return !joueur.estVivant() || joueur.getNbVictoires() >= 10;
}

void Jeu::afficherFin()
{
    cout << endl << "===== FIN DE PARTIE =====" << endl;

    if (!joueur.estVivant())
    {
        cout << "Vous avez ete vaincu. Fin de partie." << endl;
        return;
    }

    if (joueur.getNbTues() == 10)
    {
        cout << "Fin Genocidaire : tous les monstres vaincus ont ete tues." << endl;
    }
    else if (joueur.getNbEpargnes() == 10)
    {
        cout << "Fin Pacifiste : tous les monstres vaincus ont ete epargnes." << endl;
    }
    else
    {
        cout << "Fin Neutre : vous avez tue et epargne au moins un monstre." << endl;
    }
}

Monstre* Jeu::choisirMonstreAleatoire()
{
    if (monstresDisponibles.empty())
    {
        return 0;
    }

    static random_device rd;
    static mt19937 generateur(rd());
    uniform_int_distribution<int> distribution(0, (int)monstresDisponibles.size() - 1);

    return monstresDisponibles[distribution(generateur)];
}

void Jeu::chargerItems(string fichier)
{
    ifstream flux(fichier.c_str());

    if (!flux)
    {
        throw runtime_error("fichier items introuvable : " + fichier);
    }

    string ligne;
    int numeroLigne = 0;

    while (getline(flux, ligne))
    {
        numeroLigne++;

        if (ligne.empty())
        {
            continue;
        }

        vector<string> champs = decouperCSV(ligne);

        if (champs.size() == 4 && (champs[0] == "nom" || champs[0] == "Nom"))
        {
            continue;
        }

        if (champs.size() != 4)
        {
            cout << "Ligne items mal formee ignoree (" << numeroLigne << ")." << endl;
            continue;
        }

        try
        {
            string nom = champs[0];
            string type = champs[1];
            int valeur = stoi(champs[2]);
            int quantite = stoi(champs[3]);

            joueur.ajouterItem(Item(nom, type, valeur, quantite));
        }
        catch (...)
        {
            cout << "Ligne items mal formee ignoree (" << numeroLigne << ")." << endl;
        }
    }
}

void Jeu::chargerMonstres(string fichier)
{
    ifstream flux(fichier.c_str());

    if (!flux)
    {
        throw runtime_error("fichier monstres introuvable : " + fichier);
    }

    string ligne;
    int numeroLigne = 0;

    while (getline(flux, ligne))
    {
        numeroLigne++;

        if (ligne.empty())
        {
            continue;
        }

        vector<string> champs = decouperCSV(ligne);

        if (champs.size() == 10 && (champs[0] == "categorie" || champs[0] == "Categorie"))
        {
            continue;
        }

        if (champs.size() != 10)
        {
            cout << "Ligne monstres mal formee ignoree (" << numeroLigne << ")." << endl;
            continue;
        }

        try
        {
            string categorie = champs[0];
            string nom = champs[1];
            int hp = stoi(champs[2]);
            int atk = stoi(champs[3]);
            int def = stoi(champs[4]);
            int mercyGoal = stoi(champs[5]);
            int nbActions = 0;

            if (categorie == "NORMAL")
            {
                nbActions = 2;
            }
            else if (categorie == "MINIBOSS")
            {
                nbActions = 3;
            }
            else if (categorie == "BOSS")
            {
                nbActions = 4;
            }
            else
            {
                throw runtime_error("categorie inconnue");
            }

            vector<string> actionsIds;

            for (int i = 0; i < nbActions; i++)
            {
                string id = champs[6 + i];

                if (id == "-" || id.empty() || catalogueACT.chercherAction(id) == 0)
                {
                    throw runtime_error("action ACT invalide");
                }

                actionsIds.push_back(id);
            }

            if (categorie == "NORMAL")
            {
                monstresDisponibles.push_back(new MonstreNormal(nom, hp, atk, def, mercyGoal, actionsIds));
            }
            else if (categorie == "MINIBOSS")
            {
                monstresDisponibles.push_back(new MiniBoss(nom, hp, atk, def, mercyGoal, actionsIds));
            }
            else
            {
                monstresDisponibles.push_back(new Boss(nom, hp, atk, def, mercyGoal, actionsIds));
            }
        }
        catch (...)
        {
            cout << "Ligne monstres mal formee ignoree (" << numeroLigne << ")." << endl;
        }
    }

    if (monstresDisponibles.empty())
    {
        throw runtime_error("aucun monstre valide dans " + fichier);
    }
}
