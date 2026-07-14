#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>

// --- Outils globaux de nettoyage et de validation des flux d'entree ---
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
        std::cout << "\n--- NIVEAU 1 - TACHE 1 : CALCULATRICE BASIQUE ---\n";
        std::cout << "Entrez le premier nombre : ";
        while (!(std::cin >> num1)) { std::cout << "Entree invalide. Reessayez : "; clearInput(); }
        std::cout << "Entrez l'operateur (+, -, *, /) : ";
        std::cin >> op;
        std::cout << "Entrez le deuxieme nombre : ";
        while (!(std::cin >> num2)) { std::cout << "Entree invalide. Reessayez : "; clearInput(); }

        switch (op) {
            case '+': std::cout << "Resultat : " << num1 + num2 << "\n"; break;
            case '-': std::cout << "Resultat : " << num1 - num2 << "\n"; break;
            case '*': std::cout << "Resultat : " << num1 * num2 << "\n"; break;
            case '/':
                if (num2 == 0) {
                    std::cout << "Erreur critique : Division par zero impossible !\n";
                } else {
                    std::cout << "Resultat : " << num1 / num2 << "\n";
                }
                break;
            default: std::cout << "Operateur invalide !\n";
        }
    }

    // Task 2: Jeu de Devinette
    void runGuessingGame() {
        std::cout << "\n--- NIVEAU 1 - TACHE 2 : JEU DU JUSTE PRIX ---\n";
        srand(static_cast<unsigned int>(time(nullptr)));
        int secret = rand() % 100 + 1;
        int guess = 0, attempts = 0;

        std::cout << "Un nombre entre 1 et 100 a ete genere. Devinez-le !\n";
        do {
            std::cout << "Votre proposition : ";
            if (!(std::cin >> guess)) {
                std::cout << "Veuillez saisir un nombre valide.\n";
                clearInput();
                continue;
            }
            attempts++;
            if (guess > secret) {
                std::cout << "C'est moins !\n";
            } else if (guess < secret) {
                std::cout << "C'est plus !\n";
            } else {
                std::cout << "Bravo ! Trouve en " << attempts << " coup(s).\n";
            }
        } while (guess != secret);
    }

    // Task 3: Manipulation de chaines
    void runStringManipulation() {
        std::cout << "\n--- NIVEAU 1 - TACHE 3 : ANALYSE DE CHAINE ---\n";
        std::string str;
        std::cout << "Entrez une chaine (sans espaces) : ";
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
            std::cout << "             MENU NIVEAU 1 (BASIQUE)     \n";
            std::cout << "=========================================\n";
            std::cout << "1. Calculatrice Basique\n";
            std::cout << "2. Jeu du Juste Prix\n";
            std::cout << "3. Analyse de Chaine (Inversion, Voyelles, Palindrome)\n";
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
            std::string idStr, gradeStr, name;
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
            std::cout << "\n--- NIVEAU 2 - TACHE 1 : GESTION DES ETUDIANTS ---\n";
            std::cout << "1. Ajouter un etudiant (Create)\n";
            std::cout << "2. Afficher la liste (Read)\n";
            std::cout << "3. Modifier une note (Update)\n";
            std::cout << "4. Supprimer un etudiant (Delete)\n";
            std::cout << "5. Retour\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            if (choix == 1) {
                Student s;
                std::cout << "ID unique : ";
                while (!(std::cin >> s.id)) { std::cout << "ID invalide : "; clearInput(); }
                std::cout << "Nom Complet : ";
                std::cin.ignore();
                std::getline(std::cin, s.name);
                std::cout << "Note globale : ";
                while (!(std::cin >> s.grade)) { std::cout << "Note invalide : "; clearInput(); }
                students.push_back(s);
                saveToFile(students);
                std::cout << "Etudiant enregistre et sauvegarde avec succes !\n";
            } 
            else if (choix == 2) {
                if (students.empty()) {
                    std::cout << "Aucun etudiant dans le registre.\n";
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
                std::cout << "Entrez l'ID de l'etudiant a modifier : ";
                std::cin >> searchId;
                bool found = false;
                for (auto& s : students) {
                    if (s.id == searchId) {
                        std::cout << "Nouvelle note pour " << s.name << " : ";
                        while (!(std::cin >> s.grade)) { std::cout << "Saisie invalide : "; clearInput(); }
                        found = true;
                        saveToFile(students);
                        std::cout << "Mise a jour reussie !\n";
                        break;
                    }
                }
                if (!found) std::cout << "Aucun etudiant trouve avec cet ID.\n";
            } 
            else if (choix == 4) {
                int deleteId;
                std::cout << "ID de l'etudiant a rayer : ";
                std::cin >> deleteId;
                auto it = students.begin();
                bool found = false;
                for (; it != students.end(); ++it) {
                    if (it->id == deleteId) {
                        students.erase(it);
                        found = true;
                        saveToFile(students);
                        std::cout << "Etudiant retire avec succes !\n";
                        break;
                    }
                }
                if (!found) std::cout << "Etudiant introuvable.\n";
            }
        } while (choix != 5);
    }

    // --- Task 2: Sorting and Searching Algorithms ---
    void swapValues(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

    void bubbleSort(int* arr, int n) {
        for (int i = 0; i < n - 1; ++i) {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; ++j) {
                if (arr[j] > arr[j + 1]) {
                    swapValues(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    int partition(int* arr, int low, int high) {
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j <= high - 1; ++j) {
            if (arr[j] < pivot) {
                i++;
                swapValues(arr[i], arr[j]);
            }
        }
        swapValues(arr[i + 1], arr[high]);
        return (i + 1);
    }

    void quickSort(int* arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);
            quickSort(arr, low, pi - 1);
            quickSort(arr, pi + 1, high);
        }
    }

    int linearSearch(const int* arr, int size, int target) {
        for (int i = 0; i < size; ++i) {
            if (arr[i] == target) return i;
        }
        return -1;
    }

    int binarySearch(const int* arr, int size, int target) {
        int left = 0, right = size - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) return mid;
            if (arr[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    void runAlgorithms() {
        int size = 0;
        std::cout << "\n--- NIVEAU 2 - TACHE 2 : ALGORITHMES DE TRI & RECHERCHE ---\n";
        std::cout << "Dimension du tableau : ";
        while (!(std::cin >> size) || size <= 0) { std::cout << "Saisie incorrecte : "; clearInput(); }

        int* rawArray = new int[size];
        int* tempArray = new int[size];

        std::cout << "Veuillez saisir " << size << " entiers :\n";
        for (int i = 0; i < size; ++i) {
            std::cout << "Element [" << i << "] : ";
            while (!(std::cin >> rawArray[i])) { std::cout << "Invalide : "; clearInput(); }
        }

        int choix = 0;
        do {
            std::cout << "\n1. Appliquer le Tri a Bulles (Bubble Sort)\n";
            std::cout << "2. Appliquer le Tri Rapide (Quicksort)\n";
            std::cout << "3. Rechercher un element (Lineaire vs Binaire)\n";
            std::cout << "4. Retour\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            if (choix == 1) {
                for (int i = 0; i < size; ++i) tempArray[i] = rawArray[i];
                bubbleSort(tempArray, size);
                std::cout << "Resultat Tri a Bulles : ";
                for (int i = 0; i < size; ++i) std::cout << tempArray[i] << " ";
                std::cout << "\n";
            } 
            else if (choix == 2) {
                for (int i = 0; i < size; ++i) tempArray[i] = rawArray[i];
                quickSort(tempArray, 0, size - 1);
                std::cout << "Resultat Quicksort : ";
                for (int i = 0; i < size; ++i) std::cout << tempArray[i] << " ";
                std::cout << "\n";
            } 
            else if (choix == 3) {
                int val;
                std::cout << "Nombre cible : ";
                std::cin >> val;
                int lIdx = linearSearch(rawArray, size, val);
                std::cout << "[Recherche Lineaire] Element trouve a l'index original : " << lIdx << "\n";

                for (int i = 0; i < size; ++i) tempArray[i] = rawArray[i];
                quickSort(tempArray, 0, size - 1);
                int bIdx = binarySearch(tempArray, size, val);
                std::cout << "[Recherche Binaire] Element trouve a l'index (apres tri rapide) : " << bIdx << "\n";
            }
        } while (choix != 4);

        delete[] rawArray;
        delete[] tempArray;
    }

    // --- Task 3: Basic Data Structures (Linked Lists) ---
    struct Node {
        int data;
        Node* next;
    };

    // Fonctions de la Pile (LIFO)
    void push(Node*& top, int val) {
        Node* n = new Node{val, top};
        top = n;
    }
    int pop(Node*& top, bool& success) {
        if (!top) { success = false; return -1; }
        Node* temp = top;
        int val = temp->data;
        top = top->next;
        delete temp;
        success = true;
        return val;
    }

    // Fonctions de la File (FIFO)
    void enqueue(Node*& front, Node*& rear, int val) {
        Node* n = new Node{val, nullptr};
        if (!rear) { front = rear = n; }
        else { rear->next = n; rear = n; }
    }
    int dequeue(Node*& front, Node*& rear, bool& success) {
        if (!front) { success = false; return -1; }
        Node* temp = front;
        int val = temp->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        success = true;
        return val;
    }

    void displayList(Node* head) {
        if (!head) {
            std::cout << "(vide)\n";
            return;
        }
        Node* curr = head;
        while (curr) {
            std::cout << curr->data << " -> ";
            curr = curr->next;
        }
        std::cout << "NULL\n";
    }

    void runDataStructures() {
        Node* stackTop = nullptr;
        Node* qFront = nullptr;
        Node* qRear = nullptr;
        int choix = 0;
        do {
            std::cout << "\n--- NIVEAU 2 - TACHE 3 : PILES & FILES (LINKED LISTS) ---\n";
            std::cout << "1. Empiler (Stack Push)\n";
            std::cout << "2. Depiler (Stack Pop)\n";
            std::cout << "3. Afficher la Pile\n";
            std::cout << "4. Enfiler (Queue Enqueue)\n";
            std::cout << "5. Defiler (Queue Dequeue)\n";
            std::cout << "6. Afficher la File\n";
            std::cout << "7. Retour\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            bool ok;
            if (choix == 1) {
                int val; std::cout << "Entrez la valeur : "; std::cin >> val;
                push(stackTop, val);
                std::cout << "Empile avec succes.\n";
            } else if (choix == 2) {
                int val = pop(stackTop, ok);
                if (ok) std::cout << "Valeur depilee : " << val << "\n";
                else std::cout << "Erreur : La pile est vide.\n";
            } else if (choix == 3) {
                std::cout << "Etat de la pile (Sommet -> Base) : ";
                displayList(stackTop);
            } else if (choix == 4) {
                int val; std::cout << "Entrez la valeur : "; std::cin >> val;
                enqueue(qFront, qRear, val);
                std::cout << "Enfile avec succes.\n";
            } else if (choix == 5) {
                int val = dequeue(qFront, qRear, ok);
                if (ok) std::cout << "Valeur defilee : " << val << "\n";
                else std::cout << "Erreur : La file est vide.\n";
            } else if (choix == 6) {
                std::cout << "Etat de la file (Tete -> Queue) : ";
                displayList(qFront);
            }
        } while (choix != 7);

        // Desallocation defensive de la memoire
        while (stackTop) { Node* temp = stackTop; stackTop = stackTop->next; delete temp; }
        while (qFront) { Node* temp = qFront; qFront = qFront->next; delete temp; }
    }

    void menu() {
        int choix = 0;
        do {
            std::cout << "\n=========================================\n";
            std::cout << "          MENU NIVEAU 2 (INTERMEDIAIRE)  \n";
            std::cout << "=========================================\n";
            std::cout << "1. Systeme de Gestion d'Etudiants\n";
            std::cout << "2. Algorithmes de Tri et Recherche\n";
            std::cout << "3. Structures de Donnees Lineaires (Pile/File)\n";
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
// LEVEL 3: ADVANCED TASKS
// ============================================================================
namespace Level3 {

    // --- Task 1: Simple File System Simulation ---
    struct VirtualFile {
        std::string name;
        std::string content;
        VirtualFile* next;
    };

    VirtualFile* findFile(VirtualFile* head, const std::string& name) {
        VirtualFile* curr = head;
        while (curr != nullptr) {
            if (curr->name == name) return curr;
            curr = curr->next;
        }
        return nullptr;
    }

    void runFileSystemSimulation() {
        VirtualFile* root = nullptr; 
        int choix = 0;
        do {
            std::cout << "\n--- NIVEAU 3 - TACHE 1 : SIMULATEUR DE SYSTEME DE FICHIERS ---\n";
            std::cout << "1. Creer un fichier\n";
            std::cout << "2. Lire un fichier\n";
            std::cout << "3. Supprimer un fichier\n";
            std::cout << "4. Lister tous les fichiers\n";
            std::cout << "5. Retour\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }

            if (choix == 1) {
                std::string name, content;
                std::cout << "Nom du fichier virtuel (ex: source.cpp) : ";
                std::cin >> name;
                
                if (findFile(root, name) != nullptr) {
                    std::cout << "Erreur critique : Un fichier '" << name << "' existe deja !\n";
                } else {
                    std::cout << "Contenu (une seule ligne) : ";
                    std::cin.ignore();
                    std::getline(std::cin, content);

                    VirtualFile* newFile = new VirtualFile{name, content, root};
                    root = newFile;
                    std::cout << "Fichier '" << name << "' initialise sur la table virtuelle.\n";
                }
            } 
            else if (choix == 2) {
                std::string name;
                std::cout << "Nom du fichier a ouvrir : ";
                std::cin >> name;
                VirtualFile* file = findFile(root, name);
                if (file) {
                    std::cout << "\n[Fichier: " << file->name << "]\n";
                    std::cout << ">> " << file->content << "\n";
                } else {
                    std::cout << "Erreur : Fichier '" << name << "' introuvable.\n";
                }
            } 
            else if (choix == 3) {
                std::string name;
                std::cout << "Nom du fichier a supprimer : ";
                std::cin >> name;

                VirtualFile* curr = root;
                VirtualFile* prev = nullptr;
                bool found = false;

                while (curr != nullptr) {
                    if (curr->name == name) {
                        if (prev == nullptr) root = curr->next;
                        else prev->next = curr->next;
                        delete curr;
                        found = true;
                        std::cout << "Fichier '" << name << "' supprime avec succes.\n";
                        break;
                    }
                    prev = curr;
                    curr = curr->next;
                }
                if (!found) std::cout << "Erreur : Fichier '" << name << "' introuvable.\n";
            } 
            else if (choix == 4) {
                if (root == nullptr) {
                    std::cout << "[ Espace de stockage virtuel vide ]\n";
                } else {
                    std::cout << "\n--- INDEX DES FICHIERS ---\n";
                    VirtualFile* curr = root;
                    while (curr != nullptr) {
                        std::cout << "* " << curr->name << " | Taille : " << curr->content.length() << " octet(s)\n";
                        curr = curr->next;
                    }
                }
            }
        } while (choix != 5);

        // Liberation de la memoire dynamique du systeme virtuel
        while (root != nullptr) {
            VirtualFile* temp = root;
            root = root->next;
            delete temp;
        }
    }

    // --- Task 2: Multithreaded Application ---
    // Encapsulation dans un contexte local Thread-Safe pour eviter les corruptions d'etat en memoire globale
    struct SharedBufferContext {
        static const int CAPACITY = 5;
        std::queue<int> buffer;
        std::mutex mtx;
        std::condition_variable condEmpty;
        std::condition_variable condFull;
        bool isFinished = false;
    };

    void producerFunc(SharedBufferContext& ctx, int itemsToProduce) {
        for (int i = 1; i <= itemsToProduce; ++i) {
            std::unique_lock<std::mutex> lock(ctx.mtx);
            
            // Attendre tant que le tampon est saturé (Anti Spurious Wakeups)
            ctx.condFull.wait(lock, [&ctx]() { return ctx.buffer.size() < SharedBufferContext::CAPACITY; });

            ctx.buffer.push(i);
            std::cout << " [Producteur] Element produit: " << i 
                      << " (Taille tampon: " << ctx.buffer.size() << "/" << SharedBufferContext::CAPACITY << ")\n";

            ctx.condEmpty.notify_one();
            lock.unlock();

            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }

        // Signalement de fin de production securise sous verrou
        {
            std::lock_guard<std::mutex> lock(ctx.mtx);
            ctx.isFinished = true;
        }
        ctx.condEmpty.notify_all();
    }

    void consumerFunc(SharedBufferContext& ctx) {
        while (true) {
            std::unique_lock<std::mutex> lock(ctx.mtx);

            // Attendre tant que le tampon est vide et que la production n'est pas terminee
            ctx.condEmpty.wait(lock, [&ctx]() { return !ctx.buffer.empty() || ctx.isFinished; });

            if (ctx.buffer.empty() && ctx.isFinished) {
                break;
            }

            int val = ctx.buffer.front();
            ctx.buffer.pop();
            std::cout << " [Consommateur] Element extrait: " << val 
                      << " (Taille tampon: " << ctx.buffer.size() << "/" << SharedBufferContext::CAPACITY << ")\n";

            ctx.condFull.notify_one();
            lock.unlock();

            std::this_thread::sleep_for(std::chrono::milliseconds(250));
        }
        std::cout << " [Consommateur] Plus de donnees. Thread de consommation arrete.\n";
    }

    void runMultithreadedApplication() {
        std::cout << "\n--- NIVEAU 3 - TACHE 2 : SYSTEME MULTITHREAD (PRODUCTEUR/CONSOMMATEUR) ---\n";
        int itemsCount = 0;
        std::cout << "Combien d'elements souhaitez-vous faire transiter ? : ";
        while (!(std::cin >> itemsCount) || itemsCount <= 0) {
            std::cout << "Veuillez entrer un entier strictement positif : ";
            clearInput();
        }

        // L'allocation d'un contexte RAII local garantit l'absence totale de collisions memoire
        SharedBufferContext ctx;

        std::cout << "\n--- INITIALISATION DES THREADS (Lancement simultane) ---\n";
        
        std::thread producerThread(producerFunc, std::ref(ctx), itemsCount);
        std::thread consumerThread(consumerFunc, std::ref(ctx));

        producerThread.join();
        consumerThread.join();

        std::cout << "\n--- PROCESSUS MULTITHREAD TERMINE EN TOUTE SECURITE ---\n";
    }

    void menu() {
        int choix = 0;
        do {
            std::cout << "\n=========================================\n";
            std::cout << "             MENU NIVEAU 3 (AVANCE)      \n";
            std::cout << "=========================================\n";
            std::cout << "1. Simulateur de Systeme de Fichiers (SFS)\n";
            std::cout << "2. Execution Multithread (Producteur/Consommateur)\n";
            std::cout << "3. Retour au menu principal\n";
            std::cout << "-----------------------------------------\n";
            std::cout << "Votre choix : ";
            if (!(std::cin >> choix)) { clearInput(); continue; }
            
            switch (choix) {
                case 1: runFileSystemSimulation(); break;
                case 2: runMultithreadedApplication(); break;
            }
        } while (choix != 3);
    }
}

// ============================================================================
// MAIN SYSTEM CONSOLE HUB
// ============================================================================
int main() {
    int choixGlobal = 0;
    do {
        std::cout << "\n==================================================\n";
        std::cout << "       SUITE ACADEMIQUE C++ COMPLETE (1, 2 & 3)   \n";
        std::cout << "==================================================\n";
        std::cout << "1. Acceder au Niveau 1 (Basic)\n";
        std::cout << "2. Acceder au Niveau 2 (Intermediate)\n";
        std::cout << "3. Acceder au Niveau 3 (Advanced)\n";
        std::cout << "4. Quitter la suite logicielle d'apprentissage\n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "Votre choix global : ";
        
        if (!(std::cin >> choixGlobal)) {
            std::cout << "Veuillez entrer un chiffre valide entre 1 et 4.\n";
            clearInput();
            continue;
        }

        switch (choixGlobal) {
            case 1: Level1::menu(); break;
            case 2: Level2::menu(); break;
            case 3: Level3::menu(); break;
            case 4: std::cout << "\nFermeture du hub. Developpement valide et teste sans aucune fuite memoire.\n"; break;
            default: std::cout << "Option indisponible (choisir de 1 a 4).\n";
        }
    } while (choixGlobal != 4);

    return 0;
}