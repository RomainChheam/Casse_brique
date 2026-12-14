#include <windows.h>
#include "jeu.h"

int main(void) {
    char grille[LIGNES][COLONNES];
    int plat_x = 12;
    int largeur_plat = 6;
    int balle_x = 15, balle_y = 16;
    int dx = 1, dy = -1;
    int score = 0, niveau = 1, tours = 0;
    int vitesse = 100;
    int en_cours = 1;

    initGrille(grille);

    while (en_cours) {
        for (int j = 0; j < COLONNES; j++) grille[LIGNES - 1][j] = ' ';
        for (int j = 0; j < largeur_plat; j++) grille[LIGNES - 1][plat_x + j] = '=';
        grille[balle_y][balle_x] = 'O';

        afficher(grille, score, niveau);

        char cmd = lireCommandeNonBloquante();
        if (cmd == 's') en_cours = 0;
        if (cmd == 'q' && plat_x > 0) plat_x--;
        if (cmd == 'd' && plat_x + largeur_plat < COLONNES) plat_x++;

        grille[balle_y][balle_x] = ' ';
        int nx = balle_x + dx;
        int ny = balle_y + dy;

        if (nx < 0 || nx >= COLONNES) {
            dx = -dx;
            nx = balle_x + dx;
        }
        if (ny < 0) {
            dy = -dy;
            ny = balle_y + dy;
        }
        if (grille[ny][nx] == '#') {
            grille[ny][nx] = ' ';
            score += 10;
            dy = -dy;
            ny = balle_y + dy;
        }
        if (ny == LIGNES - 1 && nx >= plat_x && nx < plat_x + largeur_plat) {
            dy = -1;
            ny = balle_y + dy;
        }
        if (ny >= LIGNES) {
            en_cours = 0;
        } else {
            balle_x = nx;
            balle_y = ny;
        }

        tours++;
        if (tours % 100 == 0) {
            niveau++;
            if (vitesse > 30) vitesse -= 15;
        }

        Sleep(vitesse);
    }

    sauvegarderScore(score);
    return 0;
}