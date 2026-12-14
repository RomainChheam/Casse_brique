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
    int temps = 0;

    initGrille(grille);

    while (en_cours) {

        // Lecture des commandes
        char cmd = lireCommandeNonBloquante();

        if (cmd == 's') break;

        if (cmd == 'q' && plat_x > 0)
            plat_x--;

        if (cmd == 'd' && plat_x + largeur_plat < COLONNES)
            plat_x++;

        // Deplacement de la balle
        if (temps >= vitesse) {

            temps = 0;

            grille[balle_y][balle_x] = ' ';

            int nx = balle_x + dx;
            int ny = balle_y + dy;

            // Collision avec les murs lateraux
            if (nx < 0 || nx >= COLONNES) {
                dx = -dx;
                nx = balle_x + dx;
            }

            // Collision avec le plafond
            if (ny < 0) {
                dy = -dy;
                ny = balle_y + dy;
            }

            // Collision avec les briques
            if (ny >= 0 && ny < LIGNES &&
                grille[ny][nx] == '#') {

                grille[ny][nx] = ' ';
                score += 10;
                dy = -dy;

                // La balle reste sur sa case
                nx = balle_x;
                ny = balle_y;
            }

            // Collision avec la plateforme
            if (ny == LIGNES - 1 &&
                nx >= plat_x &&
                nx < plat_x + largeur_plat) {

                int impact = nx - plat_x;

                if (impact < 2) {
                    dx = -1;
                }
                else if (impact < 4) {
                    dx = 0;
                }
                else {
                    dx = 1;
                }

                dy = -1;

                nx = balle_x;
                ny = balle_y;
            }

            // Balle perdue
            if (ny >= LIGNES) {
                en_cours = 0;
                break;
            }
            else {
                balle_x = nx;
                balle_y = ny;
            }

            // Augmentation du niveau
            tours++;

            if (tours % 100 == 0) {
                niveau++;

                vitesse -= 15;

                if (vitesse < 30)
                    vitesse = 30;
            }
        }

        // Effacement de l'ancienne plateforme
        for (int j = 0; j < COLONNES; j++) {
            grille[LIGNES - 1][j] = ' ';
        }

        // Affichage de la plateforme
        for (int j = 0; j < largeur_plat; j++) {
            grille[LIGNES - 1][plat_x + j] = '=';
        }

        // Affichage de la balle
        grille[balle_y][balle_x] = 'O';

        afficher(grille, score, niveau);

        Sleep(20);
        temps += 20;
    }

    sauvegarderScore(score);

    return 0;
}