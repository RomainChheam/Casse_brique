#include <stdio.h>
#include <stdlib.h>
#include "jeu.h"

int main(){
    char grille[LIGNE][COLONNE];

    initGrille(grille);
    afficher(grille);

    return 0;
}