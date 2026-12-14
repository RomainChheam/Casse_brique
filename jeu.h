#ifndef JEU_H
#define JEU_H

#define LIGNES 20
#define COLONNES 30

void initGrille(char grille[LIGNES][COLONNES]);

void afficher(char grille[LIGNES][COLONNES],
              int score, int niveau);

char lireCommandeNonBloquante(void);

void sauvegarderScore(int score);

#endif