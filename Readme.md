Voici une version entièrement restructurée et épurée de votre **README.md**.

En retirant la notion rigide de « niveaux », nous réorganisons vos projets par **domaines de compétences et d'applications** (Algorithmes, Structures de données, Programmation Système, Jeux, etc.). C'est une approche beaucoup plus moderne, valorisante et standard dans le monde professionnel.

---

```markdown
# C Programming Workshop: Core Concepts, Data Structures & System Programming

[![C Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey?style=for-the-badge)](https://en.wikipedia.org/wiki/Multi-platform)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](https://opensource.org/licenses/MIT)

Ce dépôt rassemble un ensemble d'applications et de modules développés en **langage C**. Conçu comme un portfolio technique, il démontre une maîtrise progressive du langage : de la gestion des flux d'entrées/sorties de base jusqu'aux concepts avancés de la programmation système (multi-threading POSIX, gestion dynamique de la mémoire et persistance des données).

---

## 📌 Sommaire
- [Architecture du Projet](#-architecture-du-projet)
- [Catalogue des Applications](#-catalogue-des-applications)
  - [1. Utilitaires & Algorithmique de Base](#1-utilitaires--algorithmique-de-base)
  - [2. Gestion des Données & Fichiers (CRUD)](#2-gestion-des-données--fichiers-crud)
  - [3. Structures de Données Dynamiques](#3-structures-de-données-dynamiques)
  - [4. Programmation Système & Concurrence](#4-programmation-système--concurrence)
  - [5. Conception de Jeux de Console](#5-conception-de-jeux-de-console)
- [Configuration et Installation](#-configuration-et-installation)
- [Compilation et Exécution](#-compilation-et-exécution)
- [Normes de Qualité et de Sécurité](#-normes-de-qualité-et-de-sécurité)
- [Licence](#-licence)

---

## 📂 Architecture du Projet

```text
.
├── 01_Utilities_&_Algorithms/
│   ├── Task_1_Calculator/
│   │   └── calculator.c
│   ├── Task_2_String_Manipulation/
│   │   └── string_manip.c
│   └── Task_3_Sorting_Searching/
│       └── sorting_searching.c
│
├── 02_Data_Management/
│   ├── Task_1_Student_System/
│   │   └── student_system.c
│   └── Task_2_File_System_Simulation/
│       └── fs_simulation.c
│
├── 03_Data_Structures/
│   └── Task_1_Stack_&_Queue/
│       └── dsa_implementation.c
│
├── 04_System_&_Concurrency/
│   └── Task_1_Producer_Consumer/
│       └── producer_consumer.c
│
├── 05_Console_Games/
│   ├── Task_1_Guessing_Game/
│   │   └── guessing_game.c
│   └── Task_2_Tic_Tac_Toe/
│       └── tic_tac_toe.c
│
└── README.md

```

---

## 🚀 Catalogue des Applications

### 1. Utilitaires & Algorithmique de Base

Ces modules valident la logique algorithmique fondamentale et le contrôle des flux.

* **Calculatrice Arithmétique :** Gestion robuste des types à virgule flottante (`double`), nettoyage sécurisé des buffers d'entrée et prévention stricte des divisions par zéro.
* **Manipulateur de Chaînes :** Traitement brut de tableaux de caractères (`char[]`), détection de palindromes et logique d'inversion sans allocation superflue.
* **Tri & Recherche :** Implémentations comparatives d'algorithmes clés (Bubble Sort, Quicksort, Recherche linéaire et binaire) avec analyse de leur complexité temporelle respective.

### 2. Gestion des Données & Fichiers (CRUD)

Focus sur la structuration, la persistance physique et la manipulation de données d'applications.

* **Système de Gestion d'Étudiants :** Implémentation complète d'un CRUD (Create, Read, Update, Delete) en console, utilisant des structures (`struct`) et la persistance sur disque par flux de fichiers standard (`stdio.h`).
* **Simulateur de Système de Fichiers :** Modélisation en mémoire vive d'un espace disque virtuel avec création, lecture et suppression de fichiers simulés.

### 3. Structures de Données Dynamiques

Implémentations basées sur la gestion rigoureuse des pointeurs et des adresses mémoire.

* **Piles & Files (Stack & Queue) :** Création de structures de données dynamiques autorisant l'insertion et la suppression d'éléments à taille variable grâce à des listes chaînées simples, évitant ainsi tout débordement de capacité (*buffer overflow*).

### 4. Programmation Système & Concurrence

Concepts avancés de programmation parallèle et d'exclusion mutuelle.

* **Problème du Producteur-Consommateur :** Résolution d'un problème classique de synchronisation de threads à l'aide de l'API **POSIX Threads (pthreads)**. Utilisation de verrous mutuels (`mutex`) et de variables de condition pour coordonner l'accès à une ressource partagée sans provoquer d'interblocage (*deadlock*).

### 5. Conception de Jeux de Console

Logique applicative événementielle et interactive.

* **Jeu du Juste Prix :** Génération de nombres pseudo-aléatoires basés sur le temps machine (`srand(time(NULL))`) et boucle d'interaction interactive.
* **Tic-Tac-Toe :** Gestion de grilles bidimensionnelles, moteur d'évaluation des conditions de victoire ou de match nul, et gestion du tour par tour.

---

## 🛠️ Configuration et Installation

### Prérequis

Un compilateur C respectant au minimum la norme **C99** (comme `gcc` ou `clang`) est requis, ainsi que les headers de développement POSIX (fournis par défaut sur la majorité des systèmes Unix).

#### Sur Linux (Debian / Ubuntu) :

```bash
sudo apt update
sudo apt install build-essential

```

#### Sur macOS :

```bash
xcode-select --install

```

---

## 💻 Compilation et Exécution

### Applications Monothread (Algorithmes, Structures de données, Jeux)

Pour compiler un fichier de manière standard en activant tous les avertissements de sécurité :

```bash
gcc -Wall -Wextra -std=c99 03_Data_Structures/Task_1_Stack_\&_Queue/dsa_implementation.c -o dsa_demo
./dsa_demo

```

### Applications Multithread (Programmation Système)

L'utilisation des threads POSIX nécessite l'inclusion du drapeau `-pthread` lors de la compilation pour lier correctement la bibliothèque :

```bash
gcc -Wall -Wextra -pthread 04_System_\&_Concurrency/Task_1_Producer_Consumer/producer_consumer.c -o prod_cons
./prod_cons

```

---

## 🛡️ Normes de Qualité et de Sécurité

Afin d'assurer des standards professionnels de production, l'ensemble du code source de ce dépôt respecte les principes suivants :

* **Zéro Fuite Mémoire :** Chaque allocation dynamique (`malloc`, `calloc`) est impérativement libérée (`free`). Vous pouvez auditer les programmes à l'aide de l'utilitaire **Valgrind** :
```bash
valgrind --leak-check=full --show-leak-kinds=all ./votre_programme

```


* **Robustesse des Entrées :** Aucun usage de fonctions non sécurisées comme `gets()`. Le buffer d'entrée standard `stdin` est systématiquement nettoyé après chaque saisie utilisateur afin de parer aux comportements indéterminés.
* **Modularité et Propreté :** Les avertissements du compilateur (`-Wall -Wextra`) sont traités comme des erreurs. Le code est auto-documenté et hautement commenté pour faciliter la maintenance.

---

## 📄 Licence

Ce projet est open-source et distribué sous la licence **MIT**. Pour en savoir plus, veuillez consulter le fichier `LICENSE` joint.

---

*Développé avec rigueur et passion par [Fezai Hazem / fz-hazem](https://github.com/fz-hazem).

```

```