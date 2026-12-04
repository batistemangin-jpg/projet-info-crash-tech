#include <stdio.h>
#include "age_data.h"

StatsTranche calculer_stats_tranche(TabAges *tab, int tranche) {
    StatsTranche stats_vide;

    stats_vide.morts = 0;
    stats_vide.blesses_graves = 0;
    stats_vide.blesses_legers = 0;
    stats_vide.indemnes = 0;

    if (tab == NULL) {
        return stats_vide;
    }

    if (tranche < 0 || tranche >= NB_TRANCHES) {
        return stats_vide;
    }

    return tab->tranches[tranche];
}

unsigned int total_victimes_tranche(StatsTranche *st) {
    if (st == NULL) {
        return 0;
    }

    return st->morts + st->blesses_graves + st->blesses_legers + st->indemnes;
}

unsigned int valeur_critere_age(StatsTranche *st, int critere) {
    if (st == NULL) {
        return 0;
    }

    if (critere == 2) {
        return total_victimes_tranche(st);
    } else if (critere == 3) {
        return st->blesses_graves;
    }

    return st->morts;
}

int tranche_plus_touchee(TabAges *tab, int critere) {
    int i;
    int tranche_max;
    unsigned int val_max;
    unsigned int val_courante;
    int a_des_donnees;

    if (tab == NULL) {
        return -1;
    }

    tranche_max = -1;
    val_max = 0;
    a_des_donnees = 0;

    for (i = 0; i < NB_TRANCHES; i++) {
        if (total_victimes_tranche(&tab->tranches[i]) > 0) {
            val_courante = valeur_critere_age(&tab->tranches[i], critere);
            if (!a_des_donnees || val_courante > val_max) {
                val_max = val_courante;
                tranche_max = i;
                a_des_donnees = 1;
            }
        }
    }

    return tranche_max;
}

int tranche_moins_touchee(TabAges *tab, int critere) {
    int i;
    int tranche_min;
    unsigned int val_min;
    unsigned int val_courante;
    int a_des_donnees;

    if (tab == NULL) {
        return -1;
    }

    tranche_min = -1;
    val_min = 0;
    a_des_donnees = 0;

    for (i = 0; i < NB_TRANCHES; i++) {
        if (total_victimes_tranche(&tab->tranches[i]) > 0) {
            val_courante = valeur_critere_age(&tab->tranches[i], critere);
            if (!a_des_donnees || val_courante < val_min) {
                val_min = val_courante;
                tranche_min = i;
                a_des_donnees = 1;
            }
        }
    }

    return tranche_min;
}
