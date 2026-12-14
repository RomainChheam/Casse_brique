#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "jeu.h"

void initGrille(char grille[LIGNES][COLONNES]) {
    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {
            if (i >= 1 && i <= 3 && j >= 2 && j < COLONNES - 2) {
                grille[i][j] = '#';
            } else {
                grille[i][j] = ' ';
            }
        }
    }
}

void afficher(char grille[LIGNES][COLONNES], int score, int niveau) {
    system("cls");

    for (int j = 0; j < COLONNES + 2; j++) printf("-");
    printf("\n");

    for (int i = 0; i < LIGNES; i++) {
        printf("|");
        for (int j = 0; j < COLONNES; j++) {
            printf("%c", grille[i][j]);
        }
        printf("|\n");
    }

    for (int j = 0; j < COLONNES + 2; j++) printf("-");
    printf("\n");
    printf("Score : %d | Niveau : %d   (q: gauche | d: droite | s: quitter)\n", score, niveau);
}

char lireCommandeNonBloquante() {
    if (_kbhit()) {
        return (char)_getch();
    }
    return 0;
}

void sauvegarderScore(int score) {
    char nom[50];
    printf("\nPartie terminee ! Score final : %d\n", score);
    printf("Entrez votre nom (sans espace) : ");
    scanf("%49s", nom);

    FILE *f = fopen("scores.txt", "a");
    if (f != NULL) {
        fprintf(f, "%s %d\n", nom, score);
        fclose(f);
    }
}