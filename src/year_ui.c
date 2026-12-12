#include <stdio.h>
#include "year_data.h"

void vider_buffer(void);

// Affiche le récapitulatif des accidents et victimes pour une année donnée
void afficher_stats_annee(int annee, StatsAnnee *st) {
    if (st == NULL) {
        return;
    }
    printf("\n+================================+\n");
    printf("|        ANNEE %d               |\n", annee);
    printf("+--------------------------------+\n");
    printf("|  Accidents      : %6u       |\n", st->accidents);
    printf("|  Tues           : %6u       |\n", st->morts);
    printf("|  Blesses graves : %6u       |\n", st->blesses_graves);
    printf("|  Blesses legers : %6u       |\n", st->blesses_legers);
    printf("|  Indemnes       : %6u       |\n", st->indemnes);
    printf("+--------------------------------+\n");
    printf("|  Total victimes : %6u       |\n", total_victimes(st));
    printf("+================================+\n");
}

// Affiche la pire et la meilleure année selon les critères de morts, accidents et total de victimes
void afficher_extremes(TabAnnees *tab) {
    int pire_morts = pire_annee(tab, 1);
    if (pire_morts < 0) {
        printf("Aucune donnee.\n");
        return;
    }
    printf("\n+==========================================+\n");
    printf("|          COMPARAISON DES ANNEES          |\n");
    printf("+------------------+----------+------------+\n");
    printf("|  Critere         |   Pire   |  Meilleure |\n");
    printf("+------------------+----------+------------+\n");
    printf("|  Morts           |   %4d   |    %4d    |\n",
           pire_morts, meilleure_annee(tab, 1));
    printf("|  Accidents       |   %4d   |    %4d    |\n",
           pire_annee(tab, 2), meilleure_annee(tab, 2));
    printf("|  Total victimes  |   %4d   |    %4d    |\n",
           pire_annee(tab, 3), meilleure_annee(tab, 3));
    printf("+------------------+----------+------------+\n");
}

// Lance le menu interactif de consultation annuelle et de comparaison des extrêmes
void lancer_menu_year(TabAnnees *tab) {
    int choix = -1;
    int annee;
    int retour;
    StatsAnnee stats;
    if (tab == NULL) {
        printf("Erreur : tableau non initialise.\n");
        return;
    }
    do {
        printf("\n+================================+\n");
        printf("|       MENU YEAR_DATA           |\n");
        printf("+--------------------------------+\n");
        printf("|  1. Consulter une annee        |\n");
        printf("|     (%d - %d)                 |\n", ANNEE_DEBUT, ANNEE_FIN);
        printf("|  2. Meilleure et pire annee    |\n");
        printf("|  0. Quitter                    |\n");
        printf("+================================+\n");
        printf("Choix : ");
        retour = scanf("%d", &choix);
        if (retour == EOF) {
            printf("\nFin de la saisie.\n");
            choix = 0;
        } else if (retour != 1) {
            printf("Saisie invalide.\n");
            vider_buffer();
            choix = -1;
        } else {
            vider_buffer();
            if (choix == 1) {
                printf("Annee (%d - %d) : ", ANNEE_DEBUT, ANNEE_FIN);
                retour = scanf("%d", &annee);
                if (retour == EOF) {
                    printf("\nFin de la saisie.\n");
                    choix = 0;
                } else if (retour != 1) {
                    printf("Saisie invalide.\n");
                    vider_buffer();
                } else {
                    vider_buffer();
                    if (annee < ANNEE_DEBUT || annee > ANNEE_FIN) {
                        printf("Annee hors limites (%d - %d).\n", ANNEE_DEBUT, ANNEE_FIN);
                    } else {
                        stats = calculer_stats_annee(tab, annee);
                        afficher_stats_annee(annee, &stats);
                    }
                }
            } else if (choix == 2) {
                afficher_extremes(tab);
            } else if (choix != 0) {
                printf("Choix invalide.\n");
            }
        }
    } while (choix != 0);
}
