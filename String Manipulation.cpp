#include <iostream>
#include <string>
#include <cctype>  // Nécessaire pour tolower()

// 1. Fonction personnalisée pour inverser une chaîne de caractères
std::string inverserChaine(const std::string& chaine) {
    std::string chaineInversee = "";
    // On parcourt la chaîne d'origine en partant de la fin
    for (int i = static_cast<int>(chaine.length()) - 1; i >= 0; --i) {
        chaineInversee += chaine[i];
    }
    return chaineInversee;
}

// 2. Fonction personnalisée pour compter les voyelles (insensible à la casse)
int compterVoyelles(const std::string& chaine) {
    int compteur = 0;
    for (char c : chaine) {
        // Conversion en minuscule pour simplifier la comparaison
        char minuscule = std::tolower(c);
        if (minuscule == 'a' || minuscule == 'e' || minuscule == 'i' || 
            minuscule == 'o' || minuscule == 'u' || minuscule == 'y') {
            compteur++;
        }
    }
    return compteur;
}

// 3. Fonction personnalisée pour vérifier si une chaîne est un palindrome
// Un palindrome se lit de la même façon dans les deux sens (ex: "radar", "kayak")
bool estPalindrome(const std::string& chaine) {
    int debut = 0;
    int fin = static_cast<int>(chaine.length()) - 1;

    while (debut < fin) {
        // Ignore la casse lors de la comparaison
        if (std::tolower(chaine[debut]) != std::tolower(chaine[fin])) {
            return false; // Dès qu'une différence est trouvée, ce n'est pas un palindrome
        }
        debut++;
        fin--;
    }
    return true;
}

int main() {
    std::string chaineUtilisateur;

    std::cout << "=== MANIPULATION DE CHAINES DE CARACTERES ===\n" << std::endl;
    std::cout << "Entrez un mot ou une phrase (sans espaces pour le test du palindrome) : ";
    std::cin >> chaineUtilisateur;

    // --- Traitement et affichage des résultats ---
    std::cout << "\n-------------------------------------------" << std::endl;
    std::cout << "Chaine d'origine : " << chaineUtilisateur << std::endl;
    
    // Appel de la fonction d'inversion
    std::cout << "Chaine inversee  : " << inverserChaine(chaineUtilisateur) << std::endl;
    
    // Appel de la fonction de comptage des voyelles
    std::cout << "Nombre de voyelles : " << compterVoyelles(chaineUtilisateur) << std::endl;
    
    // Appel de la fonction de vérification du palindrome
    std::cout << "Est un palindrome ? : ";
    if (estPalindrome(chaineUtilisateur)) {
        std::cout << "Oui !" << std::endl;
    } else {
        std::cout << "Non." << std::endl;
    }
    std::cout << "-------------------------------------------" << std::endl;

    return 0;
}
