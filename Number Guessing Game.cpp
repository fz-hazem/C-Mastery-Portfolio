#include <iostream>
#include <cstdlib> // Nécessaire pour rand() et srand()
#include <ctime>   // Nécessaire pour time() afin d'initialiser le générateur de nombres
#include <limits>  // Nécessaire pour nettoyer le flux d'entrée

int main() {
    // 1. Initialisation du générateur de nombres aléatoires avec l'heure système
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Génération d'un nombre mystère entre 1 et 100
    int nombreMystere = (std::rand() % 100) + 1;
    int tentative = 0;
    int nombreEssais = 0;

    std::cout << "=== JEU : DEVINE LE NOMBRE ===" << std::endl;
    std::cout << "J'ai choisi un nombre entre 1 et 100. A vous de jouer !\n" << std::endl;

    // 2. Boucle principale du jeu
    do {
        std::cout << "Entrez votre proposition : ";
        
        // Validation de l'entrée utilisateur (vérifie si c'est bien un entier)
        while (!(std::cin >> tentative)) {
            std::cout << "Erreur ! Veuillez entrer un nombre entier valide : ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        nombreEssais++; // Incrémentation du compteur d'essais

        // 3. Logique de comparaison (Feedback)
        if (tentative < nombreMystere) {
            std::cout << "C'est trop bas ! Essayez encore.\n" << std::endl;
        } 
        else if (tentative > nombreMystere) {
            std::cout << "C'est trop haut ! Essayez encore.\n" << std::endl;
        } 
        else {
            std::cout << "\n Bravo ! Vous avez trouve le nombre mystere (" << nombreMystere << ") !" << std::endl;
            std::cout << "Vous avez reussi en " << nombreEssais << " tentative(s)." << std::endl;
        }

    } while (tentative != nombreMystere); // La boucle continue tant que le joueur n'a pas trouvé

    std::cout << "\nMerci d'avoir joue ! A bientot." << std::endl;

    return 0;
}