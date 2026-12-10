# ALTERDUNE — RPG en C++

**Projet académique de programmation orientée objet.**

![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white)
![POO](https://img.shields.io/badge/POO-6A0DAD?style=flat)
![UML](https://img.shields.io/badge/UML-F7A41D?style=flat&logo=uml&logoColor=white)
![VS Code](https://img.shields.io/badge/VS_Code-007ACC?style=flat&logo=visualstudiocode&logoColor=white)

## Présentation

ALTERDUNE est un jeu de rôle (RPG) en console basé sur des combats au tour par tour. Le joueur peut attaquer ses adversaires, interagir avec eux, utiliser des objets ou les épargner.

Le principe du jeu est de remporter 10 combats. La fin de la partie dépend des choix du joueur : pacifiste, neutre ou génocidaire.

## Fonctionnalités

- Combats au tour par tour : FIGHT, ACT, ITEM et MERCY.
- Gestion du personnage, de ses points de vie et de son inventaire.
- Bestiaire et différentes catégories de monstres (Normal, Miniboss, Boss).
- Chargement des objets et des monstres depuis des fichiers CSV.

## Aspects techniques

- C++ et programmation orientée objet : héritage, encapsulation, polymorphisme, composition et classes abstraites.
- Modélisation de l'architecture du jeu à l'aide d'un diagramme de classes UML (dossier `UML/`).
- Organisation du code en fichiers sources (`.cpp`) et fichiers d'en-tête (`.h`).

## Diagramme de classes UML

![Diagramme de classes ALTERDUNE](UML/UML%20final.png)

## Exécution

Compiler les fichiers `.cpp` avec un compilateur C++, puis lancer l'exécutable depuis le dossier contenant `items.csv` et `monsters.csv`.
