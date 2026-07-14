#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

// 1. Structure représentant un étudiant
struct Student {
    int id;
    std::string name;
    double grade;
};

// --- Prototypes des fonctions de gestion (CRUD) ---
void displayMenu();
void addStudent(Student*& students, int& size, int& capacity);
void displayStudents(const Student* students, int size);
void updateStudent(Student* students, int size);
void deleteStudent(Student*& students, int& size);
void saveToFile(const Student* students, int size, const std::string& filename);
void loadFromFile(Student*& students, int& size, int& capacity, const std::string& filename);
void resizeArray(Student*& students, int& capacity, int newCapacity);
void clearInput();

const std::string FILE_NAME = "students.txt";

int main() {
    int capacity = 4; // Capacité initiale du tableau dynamique
    int size = 0;     // Nombre actuel d'étudiants enregistrés
    
    // Allocation dynamique du tableau de structures (utilisation de pointeurs)
    Student* students = new Student[capacity];

    // Chargement automatique des données existantes au démarrage
    loadFromFile(students, size, capacity, FILE_NAME);

    int choix = 0;
    do {
        displayMenu();
        std::cout << "Choisissez une option : ";
        while (!(std::cin >> choix)) {
            std::cout << "Entree invalide. Choisissez un nombre entre 1 et 6 : ";
            clearInput();
        }

        switch (choix) {
            case 1:
                addStudent(students, size, capacity);
                break;
            case 2:
                displayStudents(students, size);
                break;
            case 3:
                updateStudent(students, size);
                break;
            case 4:
                deleteStudent(students, size);
                break;
            case 5:
                saveToFile(students, size, FILE_NAME);
                break;
            case 6:
                std::cout << "\nSauvegarde en cours... Au revoir !" << std::endl;
                saveToFile(students, size, FILE_NAME);
                break;
            default:
                std::cout << "Option invalide ! Veuillez reessayer." << std::endl;
        }
    } while (choix != 6);

    // Libération de la mémoire dynamique avant de quitter
    delete[] students;
    students = nullptr;

    return 0;
}

// Affiche le menu utilisateur
void displayMenu() {
    std::cout << "\n=========================================\n";
    std::cout << "    SYSTEME DE GESTION DES ETUDIANTS     \n";
    std::cout << "=========================================\n";
    std::cout << "1. Ajouter un etudiant (Create)\n";
    std::cout << "2. Afficher tous les etudiants (Read)\n";
    std::cout << "3. Modifier un etudiant (Update)\n";
    std::cout << "4. Supprimer un etudiant (Delete)\n";
    std::cout << "5. Sauvegarder les donnees\n";
    std::cout << "6. Quitter\n";
    std::cout << "-----------------------------------------\n";
}

// Redimensionne dynamiquement le tableau d'étudiants
void resizeArray(Student*& students, int& capacity, int newCapacity) {
    Student* temp = new Student[newCapacity];
    for (int i = 0; i < capacity && i < newCapacity; ++i) {
        temp[i] = students[i];
    }
    delete[] students;
    students = temp;
    capacity = newCapacity;
}

// C: AJOUTER (Create)
void addStudent(Student*& students, int& size, int& capacity) {
    if (size >= capacity) {
        resizeArray(students, capacity, capacity * 2); // Double la taille si plein
    }

    Student s;
    std::cout << "\n--- AJOUTER UN ETUDIANT ---\n";
    std::cout << "Entrez l'ID unique : ";
    while (!(std::cin >> s.id)) {
        std::cout << "ID invalide. Entrez un entier : ";
        clearInput();
    }
    
    // Vérification de l'unicité de l'ID
    for (int i = 0; i < size; ++i) {
        if (students[i].id == s.id) {
            std::cout << "Erreur : Un etudiant avec cet ID existe deja.\n";
            return;
        }
    }

    std::cout << "Entrez le nom complet : ";
    clearInput();
    std::getline(std::cin, s.name);

    std::cout << "Entrez la note globale : ";
    while (!(std::cin >> s.grade) || s.grade < 0 || s.grade > 20) {
        std::cout << "Note invalide (doit etre entre 0 et 20) : ";
        clearInput();
    }

    students[size] = s;
    size++;
    std::cout << "Etudiant ajoute avec succes !\n";
}

// R: LIRE (Read)
void displayStudents(const Student* students, int size) {
    if (size == 0) {
        std::cout << "\nAucun record trouve. La base de donnees est vide.\n";
        return;
    }

    std::cout << "\n---------------------------------------------------------\n";
    std::cout << std::left << std::setw(10) << "ID" 
              << std::setw(30) << "Nom" 
              << std::setw(10) << "Note / 20" << "\n";
    std::cout << "---------------------------------------------------------\n";
    
    for (int i = 0; i < size; ++i) {
        std::cout << std::left << std::setw(10) << students[i].id 
                  << std::setw(30) << students[i].name 
                  << std::setw(10) << std::fixed << std::setprecision(2) << students[i].grade << "\n";
    }
    std::cout << "---------------------------------------------------------\n";
}

// U: MODIFIER (Update)
void updateStudent(Student* students, int size) {
    if (size == 0) {
        std::cout << "\nAucun etudiant a modifier.\n";
        return;
    }

    int id;
    std::cout << "\nEntrez l'ID de l'etudiant a modifier : ";
    // Correction : Sécurisation de la saisie de l'ID
    while (!(std::cin >> id)) {
        std::cout << "ID invalide. Veuillez entrer un nombre entier : ";
        clearInput();
    }

    for (int i = 0; i < size; ++i) {
        if (students[i].id == id) {
            std::cout << "Etudiant trouve : " << students[i].name << " (Note actuelle: " << students[i].grade << ")\n";
            std::cout << "Entrez le nouveau nom : ";
            clearInput();
            std::getline(std::cin, students[i].name);
            
            std::cout << "Entrez la nouvelle note : ";
            while (!(std::cin >> students[i].grade) || students[i].grade < 0 || students[i].grade > 20) {
                std::cout << "Note invalide. Reessayez (0-20) : ";
                clearInput();
            }
            std::cout << "Donnees mises a jour avec succes !\n";
            return;
        }
    }
    std::cout << "Aucun etudiant trouve avec l'ID " << id << ".\n";
}

// D: SUPPRIMER (Delete)
void deleteStudent(Student*& students, int& size) {
    if (size == 0) {
        std::cout << "\nAucun etudiant a supprimer.\n";
        return;
    }

    int id;
    std::cout << "\nEntrez l'ID de l'etudiant a supprimer : ";
    // Correction : Sécurisation de la saisie de l'ID
    while (!(std::cin >> id)) {
        std::cout << "ID invalide. Veuillez entrer un nombre entier : ";
        clearInput();
    }

    for (int i = 0; i < size; ++i) {
        if (students[i].id == id) {
            for (int j = i; j < size - 1; ++j) {
                students[j] = students[j + 1];
            }
            size--;
            std::cout << "Etudiant supprime avec succes.\n";
            return;
        }
    }
    std::cout << "Etudiant non trouve.\n";
}

// Écriture des données dans un fichier
void saveToFile(const Student* students, int size, const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cerr << "Erreur lors de l'ouverture du fichier en ecriture.\n";
        return;
    }

    for (int i = 0; i < size; ++i) {
        outFile << students[i].id << "|" << students[i].name << "|" << students[i].grade << "\n";
    }
    std::cout << "Donnees sauvegardees avec succes dans '" << filename << "'.\n";
}

// Lecture des données depuis un fichier
void loadFromFile(Student*& students, int& size, int& capacity, const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        return; // Pas d'erreur si le fichier n'existe pas encore au premier démarrage
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        if (size >= capacity) {
            resizeArray(students, capacity, capacity * 2);
        }

        size_t pos1 = line.find('|');
        size_t pos2 = line.rfind('|');

        if (pos1 != std::string::npos && pos2 != std::string::npos && pos1 != pos2) {
            students[size].id = std::stoi(line.substr(0, pos1));
            students[size].name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            students[size].grade = std::stod(line.substr(pos2 + 1));
            size++;
        }
    }
    std::cout << size << " records charges avec succes depuis '" << filename << "'.\n";
}

// Utilitaire de nettoyage du flux standard
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}