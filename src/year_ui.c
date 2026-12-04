#include <stdio.h>
#include "year_data.h"

void vider_buffer(void);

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
        printf("\n=== MENU YEAR_DATA ===\n");
        printf("1. Consulter une annee (%d - %d)\n", ANNEE_DEBUT, ANNEE_FIN);
        printf("2. Meilleure et pire annee (Bonus)\n");
        printf("0. Quitter\n");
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
