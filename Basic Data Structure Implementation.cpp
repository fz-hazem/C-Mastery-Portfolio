#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// --- Outils de validation globaux ---
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ============================================================================
// LEVEL 1: BASIC TASKS
// ============================================================================
namespace Level1 {

    // Task 1: Calculatrice Basique
    void runCalculator() {
        double num1, num2;
        char op;
        std::cout << "\n--- TASK 1: BASIC CALCULATOR ---\n";
        std::cout << "Entrez le premier nombre : ";
        while (!(std::cin >> num1)) { std::cout << "Invalide. Reessayez : "; clearInput(); }
        std::cout << "Entrez l'operateur (+, -, *, /) : ";
        std::cin >> op;
        std::cout << "Entrez le deuxieme nombre : ";
        while (!(std::cin >> num2)) { std::cout << "Invalide. Reessayez : "; clearInput(); }

        switch (op) {
            case '+': std::cout << "Resultat : " << num1 + num2 << "\n"; break;
            case '-': std::cout << "Resultat : " << num1 - num2 << "\n"; break;
            case '*': std::cout << "Resultat : " << num1 * num2 << "\n"; break;
            case '/':
                if (num2 == 0) {
                    std::cout << "Erreur : Division par zero impossible !\n";
                } else {
                    std::cout << "Resultat : " << num1 / num2 << "\n";
                }
                break;
            default: std::cout << "Operateur inconnu !\n";
        }
    }

    // Task 2: Jeu de Devinette
    void runGuessingGame() {
        std::cout << "\n--- TASK 2: NUMBER GUESSING GAME ---\n";
        srand(static_cast<unsigned int>(time(nullptr)));
        int secret = rand() % 100 + 1;
        int guess = 0, attempts = 0;

        std::cout << "J'ai choisi un nombre entre 1 et 100. Devinez !\n";
        do {
            std::cout << "Votre tentative : ";
            if (!(std::cin >> guess)) {
                std::cout << "Veuillez entrer un nombre valide.\n";
                clearInput();
                continue;
            }
            attempts++;
            if (guess > secret) {
                std::cout << "Trop haut !\n";
            } else if (guess < secret) {
                std::cout << "Trop bas !\n";
            } else {
                std::cout << "Felicitations ! Trouve en " << attempts << " tentatives.\n";
            }
        } while (guess != secret);
    }

    // Task 3: Manipulation de chaines
    void runStringManipulation() {
        std::cout << "\n--- TASK 3: STRING MANIPULATION ---\n";
        std::string str;
        std::cout << "Entrez une chaine de caracteres (sans espaces) : ";
        std::cin >> str;

        // 1. Inversion
        std::string reversed = "";
        for (int i = static_cast<int>(str.length()) - 1; i >= 0; --i) {
            reversed += str[i];
        }
        std::cout << "Chaine inversee : " << reversed << "\n";

        // 2. Compter les voyelles
        int vowels = 0;
        for (char c : str) {
            char lower = tolower(c);
            if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u' || lower == 'y') {
                vowels++;
            }
        }
        std::cout << "Nombre de voyelles : " << vowels << "\n";

        // 3. Palindrome
        bool isPalindrome = true;
        int len = static_cast<int>(str.length());
        for (int i = 0; i < len / 2; ++i) {
            if (tolower(str[i]) != tolower(str[len - 1 - i])) {
                isPalindrome = false;
                break;
            }
        }
        std::cout << "Est un palindrome : " << (isPalindrome ? "Oui" : "Non") << "\n";
    }

    void menu() {
        int choix = 0;
        do {
            std::cout << "\n=========================================\n";
            std::cout << "             MENU LEVEL 1 (BASIC)        \n";
            std::cout << "=========================================\n";
            std::cout << "1. Calculatrice Basique\n";
            std::cout << "2. Jeu du Juste Prix\n";
            std::cout << "3. Analyse de Chaine (Reverse, Voyelles, Palindrome)\n";
            std::cout << "4. Retour au menu principal\n";
            std::cout << "-----------------------------------------\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }
            switch (choix) {
                case 1: runCalculator(); break;
                case 2: runGuessingGame(); break;
                case 3: runStringManipulation(); break;
            }
        } while (choix != 4);
    }
}

// ============================================================================
// LEVEL 2: INTERMEDIATE TASKS
// ============================================================================
namespace Level2 {

    // --- Task 1: Student Management System ---
    struct Student {
        int id;
        std::string name;
        double grade;
    };

    const std::string FILE_NAME = "students.txt";

    void saveToFile(const std::vector<Student>& students) {
        std::ofstream outFile(FILE_NAME);
        if (!outFile) return;
        for (const auto& s : students) {
            outFile << s.id << "," << s.name << "," << s.grade << "\n";
        }
        outFile.close();
    }

    std::vector<Student> loadFromFile() {
        std::vector<Student> students;
        std::ifstream inFile(FILE_NAME);
        if (!inFile) return students;
        std::string line;
        while (std::getline(inFile, line)) {
            std::stringstream ss(line);
            std::string item, idStr, gradeStr, name;
            if (std::getline(ss, idStr, ',') && std::getline(ss, name, ',') && std::getline(ss, gradeStr, ',')) {
                Student s;
                s.id = std::stoi(idStr);
                s.name = name;
                s.grade = std::stod(gradeStr);
                students.push_back(s);
            }
        }
        inFile.close();
        return students;
    }

    void runStudentManagement() {
        std::vector<Student> students = loadFromFile();
        int choix = 0;
        do {
            std::cout << "\n--- TASK 1: STUDENT MANAGEMENT (CRUD & FILE) ---\n";
            std::cout << "1. Ajouter un etudiant (Create)\n";
            std::cout << "2. Afficher les etudiants (Read)\n";
            std::cout << "3. Modifier la note d'un etudiant (Update)\n";
            std::cout << "4. Supprimer un etudiant (Delete)\n";
            std::cout << "5. Retour\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            if (choix == 1) {
                Student s;
                std::cout << "ID : ";
                while (!(std::cin >> s.id)) { std::cout << "Invalide : "; clearInput(); }
                std::cout << "Nom : ";
                std::cin.ignore();
                std::getline(std::cin, s.name);
                std::cout << "Note : ";
                while (!(std::cin >> s.grade)) { std::cout << "Invalide : "; clearInput(); }
                students.push_back(s);
                saveToFile(students);
                std::cout << "Etudiant ajoute et sauvegarde !\n";
            } 
            else if (choix == 2) {
                if (students.empty()) {
                    std::cout << "Aucun enregistrement trouve.\n";
                } else {
                    std::cout << std::left << std::setw(10) << "ID" << std::setw(25) << "Nom" << std::setw(10) << "Note" << "\n";
                    std::cout << "-----------------------------------------------\n";
                    for (const auto& s : students) {
                        std::cout << std::left << std::setw(10) << s.id << std::setw(25) << s.name << std::setw(10) << s.grade << "\n";
                    }
                }
            } 
            else if (choix == 3) {
                int searchId;
                std::cout << "ID de l'etudiant a modifier : ";
                std::cin >> searchId;
                bool found = false;
                for (auto& s : students) {
                    if (s.id == searchId) {
                        std::cout << "Nouvelle note pour " << s.name << " : ";
                        while (!(std::cin >> s.grade)) { std::cout << "Invalide : "; clearInput(); }
                        found = true;
                        saveToFile(students);
                        std::cout << "Note mise a jour !\n";
                        break;
                    }
                }
                if (!found) std::cout << "Etudiant introuvable.\n";
            } 
            else if (choix == 4) {
                int deleteId;
                std::cout << "ID de l'etudiant a supprimer : ";
                std::cin >> deleteId;
                auto it = students.begin();
                bool found = false;
                for (; it != students.end(); ++it) {
                    if (it->id == deleteId) {
                        students.erase(it);
                        found = true;
                        saveToFile(students);
                        std::cout << "Etudiant supprime et registre mis a jour !\n";
                        break;
                    }
                }
                if (!found) std::cout << "Etudiant introuvable.\n";
            }
        } while (choix != 5);
    }

    // --- Task 2: Sorting and Searching Algorithms ---
    void echanger(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

    void bubbleSort(int* arr, int n) {
        for (int i = 0; i < n - 1; ++i) {
            bool echange = false;
            for (int j = 0; j < n - i - 1; ++j) {
                if (arr[j] > arr[j + 1]) {
                    echanger(arr[j], arr[j + 1]);
                    echange = true;
                }
            }
            if (!echange) break;
        }
    }

    int partitionner(int* arr, int bas, int haut) {
        int pivot = arr[haut];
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
            int p = partitionner(arr, bas, haut);
            quickSort(arr, bas, p - 1);
            quickSort(arr, p + 1, haut);
        }
    }

    int linearSearch(const int* arr, int taille, int cible) {
        for (int i = 0; i < taille; ++i) {
            if (arr[i] == cible) return i;
        }
        return -1;
    }

    int binarySearch(const int* arr, int taille, int cible) {
        int gauche = 0, droite = taille - 1;
        while (gauche <= droite) {
            int milieu = gauche + (droite - gauche) / 2;
            if (arr[milieu] == cible) return milieu;
            if (arr[milieu] < cible) gauche = milieu + 1;
            else droite = milieu - 1;
        }
        return -1;
    }

    void runAlgorithms() {
        int taille = 0;
        std::cout << "\n--- TASK 2: SORTING & SEARCHING ---\n";
        std::cout << "Taille du tableau : ";
        while (!(std::cin >> taille) || taille <= 0) { std::cout << "Taille invalide : "; clearInput(); }

        int* tabOriginal = new int[taille];
        int* tabTravail = new int[taille];

        std::cout << "Saisissez les " << taille << " elements :\n";
        for (int i = 0; i < taille; ++i) {
            std::cout << "Element [" << i << "] : ";
            while (!(std::cin >> tabOriginal[i])) { std::cout << "Invalide : "; clearInput(); }
        }

        int choix = 0;
        do {
            std::cout << "\n1. Executer Tri a Bulles\n2. Executer Quicksort\n3. Recherche Lineaire & Binaire\n4. Quitter\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            if (choix == 1) {
                for (int i = 0; i < taille; ++i) tabTravail[i] = tabOriginal[i];
                bubbleSort(tabTravail, taille);
                std::cout << "Resultat Tri a Bulles : ";
                for (int i = 0; i < taille; ++i) std::cout << tabTravail[i] << " ";
                std::cout << "\n";
            } 
            else if (choix == 2) {
                for (int i = 0; i < taille; ++i) tabTravail[i] = tabOriginal[i];
                quickSort(tabTravail, 0, taille - 1);
                std::cout << "Resultat Quicksort : ";
                for (int i = 0; i < taille; ++i) std::cout << tabTravail[i] << " ";
                std::cout << "\n";
            } 
            else if (choix == 3) {
                int cible;
                std::cout << "Element a chercher : ";
                std::cin >> cible;
                int idxLin = linearSearch(tabOriginal, taille, cible);
                std::cout << "[Recherche Lineaire] Index : " << idxLin << "\n";

                for (int i = 0; i < taille; ++i) tabTravail[i] = tabOriginal[i];
                quickSort(tabTravail, 0, taille - 1);
                int idxBin = binarySearch(tabTravail, taille, cible);
                std::cout << "[Recherche Binaire (sur tableau trie)] Index : " << idxBin << "\n";
            }
        } while (choix != 4);

        delete[] tabOriginal;
        delete[] tabTravail;
    }

    // --- Task 3: Basic Data Structures (Linked Lists) ---
    struct Node {
        int data;
        Node* next;
    };

    // Fonctions de la Pile
    void push(Node*& top, int val) {
        Node* n = new Node{val, top};
        top = n;
    }
    int pop(Node*& top, bool& ok) {
        if (!top) { ok = false; return -1; }
        Node* temp = top;
        int val = temp->data;
        top = top->next;
        delete temp;
        ok = true;
        return val;
    }

    // Fonctions de la File
    void enqueue(Node*& front, Node*& rear, int val) {
        Node* n = new Node{val, nullptr};
        if (!rear) { front = rear = n; }
        else { rear->next = n; rear = n; }
    }
    int dequeue(Node*& front, Node*& rear, bool& ok) {
        if (!front) { ok = false; return -1; }
        Node* temp = front;
        int val = temp->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        ok = true;
        return val;
    }

    void runDataStructures() {
        Node* stackTop = nullptr;
        Node* qFront = nullptr;
        Node* qRear = nullptr;
        int choix = 0;
        do {
            std::cout << "\n--- TASK 3: STRUCTURES DE DONNEES ---\n";
            std::cout << "1. Empiler (Stack Push)\n2. Depiler (Stack Pop)\n3. Enfiler (Queue Enqueue)\n4. Defiler (Queue Dequeue)\n5. Quitter\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            bool ok;
            if (choix == 1) {
                int val; std::cout << "Valeur : "; std::cin >> val;
                push(stackTop, val);
            } else if (choix == 2) {
                int val = pop(stackTop, ok);
                if (ok) std::cout << "Depile : " << val << "\n";
                else std::cout << "La pile est vide.\n";
            } else if (choix == 3) {
                int val; std::cout << "Valeur : "; std::cin >> val;
                enqueue(qFront, qRear, val);
            } else if (choix == 4) {
                int val = dequeue(qFront, qRear, ok);
                if (ok) std::cout << "Defile : " << val << "\n";
                else std::cout << "La file est vide.\n";
            }
        } while (choix != 5);

        // Nettoyage de la mémoire dynamique
        while (stackTop) { Node* t = stackTop; stackTop = stackTop->next; delete t; }
        while (qFront) { Node* t = qFront; qFront = qFront->next; delete t; }
    }

    void menu() {
        int choix = 0;
        do {
            std::cout << "\n=========================================\n";
            std::cout << "           MENU LEVEL 2 (INTERMEDIATE)   \n";
            std::cout << "=========================================\n";
            std::cout << "1. Gestion d'Etudiants (CRUD + Fichier)\n";
            std::cout << "2. Algorithmes de Tri et de Recherche\n";
            std::cout << "3. Structures de Donnees (Pile / File par liste chainee)\n";
            std::cout << "4. Retour au menu principal\n";
            std::cout << "-----------------------------------------\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }
            switch (choix) {
                case 1: runStudentManagement(); break;
                case 2: runAlgorithms(); break;
                case 3: runDataStructures(); break;
            }
        } while (choix != 4);
    }
}

// ============================================================================
// MAIN SYSTEM CONSOLE
// ============================================================================
int main() {
    int choix = 0;
    do {
        std::cout << "\n==================================================\n";
        std::cout << "     SUITE ACADEMIQUE C++ : NIVEAUX 1 & 2         \n";
        std::cout << "==================================================\n";
        std::cout << "1. Acceder aux Taches du Niveau 1 (Basic)\n";
        std::cout << "2. Acceder aux Taches du Niveau 2 (Intermediate)\n";
        std::cout << "3. Quitter le programme\n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "Votre choix global : ";
        
        if (!(std::cin >> choix)) {
            std::cout << "Veuillez entrer une option valide (1, 2 ou 3).\n";
            clearInput();
            continue;
        }

        switch (choix) {
            case 1: Level1::menu(); break;
            case 2: Level2::menu(); break;
            case 3: std::cout << "\nFermeture du hub. Developpement valide !\n"; break;
            default: std::cout << "Option hors limites (1-3).\n";
        }
    } while (choix != 3);

    return 0;
}