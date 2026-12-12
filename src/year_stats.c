#include <stdio.h>
#include "year_data.h"

// retourne la copie des stats pour une annee donnee
StatsAnnee calculer_stats_annee(TabAnnees *tab, int annee) {
    StatsAnnee vide = {0, 0, 0, 0, 0, 0, 0};
    int idx;

    if (tab == NULL) {
        return vide;
    }
    idx = annee_idx(annee);
    if (idx < 0) {
        return vide;
    }
    return tab->annees[idx];
}

// somme de toutes les victimes (morts + blesses + indemnes)
unsigned int total_victimes(StatsAnnee *st) {
    if (st == NULL) {
        return 0;
    }
    return st->morts + st->blesses_graves + st->blesses_legers + st->indemnes;
}

// renvoie l'annee avec le plus de morts (1), accidents (2) ou victimes (3)
int pire_annee(TabAnnees *tab, int critere) {
    int i;
    int pire;
    unsigned int val;
    unsigned int max_val;

    if (tab == NULL) {
        return -1;
    }
    pire = ANNEE_DEBUT;
    max_val = 0;

    for (i = 0; i < NB_ANNEES; i++) {
        if (critere == 1) {
            val = tab->annees[i].morts;
        } else if (critere == 2) {
            val = tab->annees[i].accidents;
        } else {
            val = total_victimes(&tab->annees[i]);
        }
        if (val > max_val) {
            max_val = val;
            pire = ANNEE_DEBUT + i;
        }
    }
    return pire;
}

// renvoie l'annee avec le moins de morts (1), accidents (2) ou victimes (3)
int meilleure_annee(TabAnnees *tab, int critere) {
    int i;
    int meilleure;
    unsigned int val;
    unsigned int min_val;

    if (tab == NULL) {
        return -1;
    }
    meilleure = ANNEE_DEBUT;
    min_val = (unsigned int)-1;

    for (i = 0; i < NB_ANNEES; i++) {
        if (critere == 1) {
            val = tab->annees[i].morts;
        } else if (critere == 2) {
            val = tab->annees[i].accidents;
        } else {
            val = total_victimes(&tab->annees[i]);
        }
        if (val < min_val) {
            min_val = val;
            meilleure = ANNEE_DEBUT + i;
        }
    }
    return meilleure;
}
