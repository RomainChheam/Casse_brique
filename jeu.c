#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include "jeu.h"

void initGrille(char grille[LIGNES][COLONNES]) {

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {

            if (i >= 1 && i <= 3 &&
                j >= 2 && j < COLONNES - 2) {

                grille[i][j] = '#';
            }
            else {
                grille[i][j] = ' ';
            }
        }
    }

    system("cls");

    // Masquer le curseur de la console
    CONSOLE_CURSOR_INFO curseur;

    GetConsoleCursorInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &curseur
    );

    curseur.bVisible = FALSE;

    SetConsoleCursorInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &curseur
    );
}


void afficher(char grille[LIGNES][COLONNES],
              int score, int niveau) {

    // Replacer le curseur en haut a gauche
    COORD position = {0, 0};

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE), position
    );

    for (int j = 0; j < COLONNES + 2; j++) {
        printf("-");
    }

    printf("\n");

    for (int i = 0; i < LIGNES; i++) {

        printf("|");

        for (int j = 0; j < COLONNES; j++) {
            printf("%c", grille[i][j]);
        }

        printf("|\n");
    }

    for (int j = 0; j < COLONNES + 2; j++) {
        printf("-");
    }

    printf("\n");

    printf("Score : %d | Niveau : %d\n",
           score, niveau);

    printf("Q : gauche | D : droite | S : quitter\n");
}


char lireCommandeNonBloquante(void) {


    //permet de ne pas garder les touches appuyer dans la console
        while (_kbhit()) {
        _getch();
    }

    if (GetAsyncKeyState('S') & 0x8000)
        return 's';

    if (GetAsyncKeyState('Q') & 0x8000)
        return 'q';

    if (GetAsyncKeyState('D') & 0x8000)
        return 'd';

    return 0;
}


void sauvegarderScore(int score) {

    char nom[50];

    // Effacer la console
    system("cls");

    // Retablir le curseur
    CONSOLE_CURSOR_INFO curseur;

    GetConsoleCursorInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &curseur
    );

    curseur.bVisible = TRUE;

    SetConsoleCursorInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &curseur
    );

    printf("Partie terminee !\n");
    printf("Score final : %d\n", score);

    printf("Entrez votre nom (sans espace) : ");
    scanf("%49s", nom);

    FILE *f = fopen("scores.txt", "a");

    if (f != NULL) {
        fprintf(f, "%s %d\n", nom, score);
        fclose(f);
    }
}