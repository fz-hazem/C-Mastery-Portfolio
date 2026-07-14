#include <iostream>
#include <limits> // Nécessaire pour nettoyer le flux d'entrée en cas d'erreur

// Fonction utilitaire pour vider le tampon d'entrée en cas de mauvaise saisie
void viderFlux() {
    std::cin.clear(); 
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    double nombre1{0.0};
    double nombre2{0.0};
    char operateur{' '};
    char continuer{'o'};

    std::cout << "=== BIENVENUE DANS VOTRE CALCULATRICE C++ ===\n" << std::endl;

    do {
        // 1. Saisie du premier nombre avec validation
        std::cout << "Entrez le premier nombre : ";
        while (!(std::cin >> nombre1)) {
            std::cout << "Erreur ! Veuillez entrer un nombre valide : ";
            viderFlux();
        }

        // 2. Saisie de l'opérateur
        std::cout << "Entrez l'operateur (+, -, *, /) : ";
        std::cin >> operateur;

        // 3. Saisie du deuxième nombre avec validation
        std::cout << "Entrez le deuxieme nombre : ";
        while (!(std::cin >> nombre2)) {
            std::cout << "Erreur ! Veuillez entrer un nombre valide : ";
            viderFlux();
        }

        // 4. Traitement des opérations avec switch case
        std::cout << "\nResultat : ";
        switch (operateur) {
            case '+':
                std::cout << nombre1 << " + " << nombre2 << " = " << (nombre1 + nombre2) << std::endl;
                break;
                
            case '-':
                std::cout << nombre1 << " - " << nombre2 << " = " << (nombre1 - nombre2) << std::endl;
                break;
                
            case '*':
                std::cout << nombre1 << " * " << nombre2 << " = " << (nombre1 * nombre2) << std::endl;
                break;
                
            case '/':
                // Gestion rigoureuse de la division par zéro
                if (nombre2 == 0.0) {
                    std::cout << "Erreur ! Division par zero impossible." << std::endl;
                } else {
                    std::cout << nombre1 << " / " << nombre2 << " = " << (nombre1 / nombre2) << std::endl;
                }
                break;
                
            default:
                std::cout << "Operateur invalide ('" << operateur << "')." << std::endl;
                break;
        }

        // 5. Demander à l'utilisateur s'il souhaite continuer
        std::cout << "\nVoulez-vous effectuer un autre calcul ? (o/n) : ";
        std::cin >> continuer;
        std::cout << "-------------------------------------------\n" << std::endl;

    } while (continuer == 'o' || continuer == 'O');

    std::cout << "Merci d'avoir utilise la calculatrice. Au revoir !" << std::endl;

    return 0;
}