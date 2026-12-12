#include <stdio.h>
#include "age_data.h"

// Compte les victimes d'un chaînon selon les filtres de type et de genre
unsigned int compter_filtre_age(ChainonAge *c, int type, int genre) {
    unsigned int total = 0;
    int t, g;
    for (t = 0; t < 3; t++) {
        if (type == 0 || type == t + 1) {
            for (g = 0; g < 3; g++) {
                if (genre == 0 || genre == g + 1) {
                    total += c->nb[t][g];
                }
            }
        }
    }
    return total;
}

// Additionne les victimes filtrées sur toute la liste chaînée d'âges
unsigned long total_filtre_age(ChainonAge *tete, int type, int genre) {
    unsigned long total = 0;
    ChainonAge *c;
    for (c = tete; c != NULL; c = c->suivant) {
        total += compter_filtre_age(c, type, genre);
    }
    return total;
}
