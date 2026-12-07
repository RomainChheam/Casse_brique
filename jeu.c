#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "jeu.h"

void initGrille(char grille[LIGNES][COLONNES])
{
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 30; j++) {
            if (i >= 1 && i <= 3 && j >= 2 && j < 28) { // Mettre sur 3 lignes les briques
                grille[i][j] = '#';
            } else {
                grille[i][j] = ' ';
            }
        }
    }
}

void afficher(char grille[LIGNES][COLONNES])
{
    for (int j = 0; j < 32; j++) printf("-");
    printf("\n");
    for (int i = 0; i < 20; i++) {
        printf("|");
        for (int j = 0; j < 30; j++) {
            printf("%c", grille[i][j]);
        }
        printf("|\n");
    }
    for (int j = 0; j < 32; j++) printf("-");
    printf("\n");
}

char lireCommandeNonBloquante(void) {
    if (_kbhit()) {
        return (char)_getch();
    }
    return 0;
}
