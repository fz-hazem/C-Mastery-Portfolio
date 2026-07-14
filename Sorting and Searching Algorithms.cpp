#include <iostream>
#include <limits>
#include <chrono> // Pour mesurer le temps d'exécution réel si besoin
#include <iomanip>

// --- Prototypes des fonctions ---
void genererTableau(int* arr, int taille);
void afficherTableau(const int* arr, int taille);
void copierTableau(const int* source, int* destination, int taille);
void clearInput();

// Algorithmes de tri
void bubbleSort(int* arr, int n);
void quickSort(int* arr, int bas, int haut);
int partitionner(int* arr, int bas, int haut);
void echanger(int& a, int& b);

// Algorithmes de recherche
int linearSearch(const int* arr, int taille, int cible);
int binarySearch(const int* arr, int taille, int cible);

// Comparatif de complexité
void afficherComplexites();

int main() {
    int taille = 0;

    std::cout << "=== ALGORITHMES DE TRI ET DE RECHERCHE C++ ===\n" << std::endl;
    
    // 1. Saisie de la taille du tableau dynamique
    std::cout << "Entrez la taille du tableau a tester : ";
    while (!(std::cin >> taille) || taille <= 0) {
        std::cout << "Veuillez entrer un entier strictement positif : ";
        clearInput();
    }

    // Allocation dynamique du tableau original et de sa copie de travail
    int* tableauOriginal = new int[taille];
    int* tableauTravail = new int[taille];

    // Génération et remplissage du tableau par l'utilisateur
    genererTableau(tableauOriginal, taille);

    int choix = 0;
    do {
        std::cout << "\n=========================================\n";
        std::cout << "                 MENU                    \n";
        std::cout << "=========================================\n";
        std::cout << "1. Tester le Tri a Bulles (Bubble Sort)\n";
        std::cout << "2. Tester le Tri Rapide (Quicksort)\n";
        std::cout << "3. Rechercher un element\n";
        std::cout << "4. Comparer les complexites theoriques (Big-O)\n";
        std::cout << "5. Saisir un nouveau tableau\n";
        std::cout << "6. Quitter\n";
        std::cout << "-----------------------------------------\n";
        std::cout << "Votre choix : ";
        
        while (!(std::cin >> choix)) {
            std::cout << "Choix invalide. Entrez un nombre entre 1 et 6 : ";
            clearInput();
        }

        switch (choix) {
            case 1: {
                copierTableau(tableauOriginal, tableauTravail, taille);
                std::cout << "\nTableau avant tri : ";
                afficherTableau(tableauTravail, taille);

                bubbleSort(tableauTravail, taille);

                std::cout << "Tableau apres Tri a Bulles : ";
                afficherTableau(tableauTravail, taille);
                break;
            }
            case 2: {
                copierTableau(tableauOriginal, tableauTravail, taille);
                std::cout << "\nTableau avant tri : ";
                afficherTableau(tableauTravail, taille);

                quickSort(tableauTravail, 0, taille - 1);

                std::cout << "Tableau apres Tri Rapide (Quicksort) : ";
                afficherTableau(tableauTravail, taille);
                break;
            }
            case 3: {
                int cible = 0;
                std::cout << "\nEntrez la valeur a rechercher : ";
                while (!(std::cin >> cible)) {
                    std::cout << "Entree invalide. Entrez un entier : ";
                    clearInput();
                }

                // Pour tester les deux types de recherche, on utilise le tableau original (non trié)
                // pour la recherche linéaire, et le tableau trié pour la recherche binaire.
                std::cout << "\n--- 1. Recherche Lineaire (sur tableau non trie) ---" << std::endl;
                int idxLineaire = linearSearch(tableauOriginal, taille, cible);
                if (idxLineaire != -1) {
                    std::cout << "-> Trouve a l'index " << idxLineaire << " (Recherche Lineaire)." << std::endl;
                } else {
                    std::cout << "-> Element non trouve." << std::endl;
                }

                std::cout << "\n--- 2. Recherche Binaire (sur tableau prealablement trie) ---" << std::endl;
                copierTableau(tableauOriginal, tableauTravail, taille);
                quickSort(tableauTravail, 0, taille - 1);
                
                int idxBinaire = binarySearch(tableauTravail, taille, cible);
                if (idxBinaire != -1) {
                    std::cout << "-> Trouve a l'index " << idxBinaire << " du tableau trie : ";
                    afficherTableau(tableauTravail, taille);
                } else {
                    std::cout << "-> Element non trouve dans le tableau trie." << std::endl;
                }
                break;
            }
            case 4:
                afficherComplexites();
                break;

            case 5: {
                // Libération de l'ancien tableau pour éviter les fuites de mémoire
                delete[] tableauOriginal;
                delete[] tableauTravail;

                std::cout << "\nEntrez la taille du nouveau tableau : ";
                while (!(std::cin >> taille) || taille <= 0) {
                    std::cout << "Taille invalide. Reessayez : ";
                    clearInput();
                }
                tableauOriginal = new int[taille];
                tableauTravail = new int[taille];
                genererTableau(tableauOriginal, taille);
                break;
            }
            case 6:
                std::cout << "\nFin du programme. Developpement C++ valide !" << std::endl;
                break;

            default:
                std::cout << "Option invalide." << std::endl;
        }

    } while (choix != 6);

    // Libération finale de la mémoire dynamique
    delete[] tableauOriginal;
    delete[] tableauTravail;

    return 0;
}

// --- Implémentation des utilitaires ---

void genererTableau(int* arr, int taille) {
    std::cout << "Entrez les " << taille << " elements du tableau un par un :\n";
    for (int i = 0; i < taille; ++i) {
        std::cout << "Element [" << i << "] : ";
        while (!(std::cin >> arr[i])) {
            std::cout << "Invalide. Entrez un entier pour [" << i << "] : ";
            clearInput();
        }
    }
}

void afficherTableau(const int* arr, int taille) {
    std::cout << "[ ";
    for (int i = 0; i < taille; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "]" << std::endl;
}

void copierTableau(const int* source, int* destination, int taille) {
    for (int i = 0; i < taille; ++i) {
        destination[i] = source[i];
    }
}

void echanger(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// --- Implémentation des Algorithmes de Tri ---

// 1. Tri à Bulles (Bubble Sort) - O(n^2)
void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        bool echange = false; // Correction de l'accent
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                echanger(arr[j], arr[j + 1]);
                echange = true; // Correction du nom de variable (suppression de l'accent et de la faute de frappe)
            }
        }
        if (!echange) break; // Arrêt anticipé si déjà trié
    }
}

// 2. Tri Rapide (Quicksort) - O(n log n)
int partitionner(int* arr, int bas, int haut) {
    int pivot = arr[haut]; // Choix du dernier élément comme pivot
    int i = (bas - 1); 

    for (int j = bas; j <= haut - 1; ++j) {
        if (arr[j] < pivot) {
            i++;
            echanger(arr[i], arr[j]);
        }
    }
    echanger(arr[i + 1], arr[haut]);
    return (i + 1);
}

void quickSort(int* arr, int bas, int haut) {
    if (bas < haut) {
        int indexPivot = partitionner(arr, bas, haut);
        quickSort(arr, bas, indexPivot - 1);
        quickSort(arr, indexPivot + 1, haut);
    }
}

// --- Implémentation des Algorithmes de Recherche ---

// 1. Recherche Linéaire (Linear Search) - O(n)
int linearSearch(const int* arr, int taille, int cible) {
    for (int i = 0; i < taille; ++i) {
        if (arr[i] == cible) {
            return i;
        }
    }
    return -1;
}

// 2. Recherche Binaire (Binary Search) - O(log n)
int binarySearch(const int* arr, int taille, int cible) {
    int gauche = 0;
    int droite = taille - 1;

    while (gauche <= droite) {
        int milieu = gauche + (droite - gauche) / 2;

        if (arr[milieu] == cible) {
            return milieu;
        }
        if (arr[milieu] < cible) {
            gauche = milieu + 1;
        } else {
            droite = milieu - 1;
        }
    }
    return -1; 
}

// --- Analyse comparative de complexité ---
void afficherComplexites() {
    std::cout << "\n=========================================================\n";
    std::cout << "           COMPLEXITE DES ALGORITHMES (BIG-O)            \n";
    std::cout << "=========================================================\n";
    std::cout << std::left << std::setw(20) << "Algorithme" 
              << std::setw(18) << "Meilleur Cas" 
              << std::setw(18) << "Cas Moyen" 
              << std::setw(18) << "Pire Cas" << "\n";
    std::cout << "---------------------------------------------------------\n";
    std::cout << std::setw(20) << "Tri a Bulles" 
              << std::setw(18) << "O(n)" 
              << std::setw(18) << "O(n^2)" 
              << std::setw(18) << "O(n^2)" << "\n";
    std::cout << std::setw(20) << "Tri Rapide" 
              << std::setw(18) << "O(n log n)" 
              << std::setw(18) << "O(n log n)" 
              << std::setw(18) << "O(n^2)" << "\n";
    std::cout << "---------------------------------------------------------\n";
    std::cout << std::setw(20) << "Recherche Lineaire" 
              << std::setw(18) << "O(1)" 
              << std::setw(18) << "O(n)" 
              << std::setw(18) << "O(n)" << "\n";
    std::cout << std::setw(20) << "Recherche Binaire" 
              << std::setw(18) << "O(1)" 
              << std::setw(18) << "O(log n)" 
              << std::setw(18) << "O(log n)" << "\n";
    std::cout << "=========================================================\n";
}