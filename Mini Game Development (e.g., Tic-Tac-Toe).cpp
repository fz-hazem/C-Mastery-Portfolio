#include <stdio.h>
#include <stdlib.h>

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    double num1, num2, result;
    char op;

    printf("=== Calculatrice Simple ===\n");
    
    // Lecture sécurisée du premier nombre
    printf("Entrez le premier nombre : ");
    if (scanf("%lf", &num1) != 1) {
        fprintf(stderr, "Erreur : Entrée invalide.\n");
        return EXIT_FAILURE;
    }

    // Lecture sécurisée de l'opérateur
    printf("Entrez l'operateur (+, -, *, /) : ");
    clear_input_buffer();
    if (scanf("%c", &op) != 1) {
        fprintf(stderr, "Erreur : Entrée invalide.\n");
        return EXIT_FAILURE;
    }

    // Lecture sécurisée du second nombre
    printf("Entrez le deuxieme nombre : ");
    if (scanf("%lf", &num2) != 1) {
        fprintf(stderr, "Erreur : Entrée invalide.\n");
        return EXIT_FAILURE;
    }

    // Traitement de l'opération
    switch (op) {
        case '+':
            result = num1 + num2;
            printf("Resultat : %.4f\n", result);
            break;
        case '-':
            result = num1 - num2;
            printf("Resultat : %.4f\n", result);
            break;
        case '*':
            result = num1 * num2;
            printf("Resultat : %.4f\n", result);
            break;
        case '/':
            // Gestion stricte de la division par zéro
            if (num2 == 0.0) {
                fprintf(stderr, "Erreur : Division par zero impossible.\n");
                return EXIT_FAILURE;
            }
            result = num1 / num2;
            printf("Resultat : %.4f\n", result);
            break;
        default:
            fprintf(stderr, "Erreur : Operateur '%c' non reconnu.\n", op);
            return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}