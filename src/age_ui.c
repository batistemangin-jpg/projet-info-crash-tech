#include <stdio.h>
#include "age_data.h"

void vider_buffer_age(void) {
    int c;
    int garde;

    garde = 0;
    while (garde < 4096) {
        c = getchar();
        if (c == '\n' || c == EOF) {
            break;
        }
        garde++;
    }
}

void afficher_nom_tranche(int tranche) {
    if (tranche == 0) {
        printf("0 - 17 ans");
    } else if (tranche == 1) {
        printf("18 - 24 ans");
    } else if (tranche == 2) {
        printf("25 - 44 ans");
    } else if (tranche == 3) {
        printf("45 - 64 ans");
    } else if (tranche == 4) {
        printf("65 - 74 ans");
    } else if (tranche == 5) {
        printf("75 ans et plus");
    } else {
        printf("Tranche inconnue");
    }
}

void afficher_stats_tranche(int tranche, StatsTranche *st) {
    if (st == NULL) {
        return;
    }

    printf("\n--- Resultats tranche ");
    afficher_nom_tranche(tranche);
    printf(" ---\n");
    printf("Morts           : %u\n", st->morts);
    printf("Blesses graves  : %u\n", st->blesses_graves);
    printf("Blesses legers  : %u\n", st->blesses_legers);
    printf("Indemnes        : %u\n", st->indemnes);
    printf("Total victimes  : %u\n", total_victimes_tranche(st));
}

void afficher_bonus_ages(TabAges *tab) {
    int t_plus;
    int t_moins;
    StatsTranche st_plus;
    StatsTranche st_moins;

    if (tab == NULL) {
        printf("Erreur : tableau non initialise.\n");
        return;
    }

    t_plus = tranche_plus_touchee(tab, 1);
    t_moins = tranche_moins_touchee(tab, 1);

    if (t_plus < 0 || t_moins < 0) {
        printf("\nAucune donnee d'age disponible pour le bonus.\n");
        return;
    }

    st_plus = calculer_stats_tranche(tab, t_plus);
    st_moins = calculer_stats_tranche(tab, t_moins);

    printf("\n=== BONUS : TRANCHES D'AGE ===\n");
    printf("Tranche la plus touchee (morts)  : ");
    afficher_nom_tranche(t_plus);
    printf(" (%u morts, %u victimes)\n", st_plus.morts, total_victimes_tranche(&st_plus));

    printf("Tranche la moins touchee (morts) : ");
    afficher_nom_tranche(t_moins);
    printf(" (%u morts, %u victimes)\n", st_moins.morts, total_victimes_tranche(&st_moins));
}

void lancer_menu_age(TabAges *tab) {
    int choix;
    int essais_invalides;
    StatsTranche stats;

    if (tab == NULL) {
        printf("Erreur : tableau non initialise.\n");
        return;
    }

    choix = -1;
    essais_invalides = 0;

    while (choix != 9 && essais_invalides < 50) {
        printf("\n=== MENU AGE_DATA ===\n");
        printf("0. 0 - 17 ans\n");
        printf("1. 18 - 24 ans\n");
        printf("2. 25 - 44 ans\n");
        printf("3. 45 - 64 ans\n");
        printf("4. 65 - 74 ans\n");
        printf("5. 75 ans et plus\n");
        printf("6. Bonus : tranche la plus et moins touchee\n");
        printf("9. Quitter\n");
        printf("Choix : ");

        if (scanf("%d", &choix) != 1) {
            printf("Saisie invalide.\n");
            vider_buffer_age();
            choix = -1;
            essais_invalides++;
            continue;
        }
        vider_buffer_age();
        essais_invalides = 0;

        if (choix >= 0 && choix < NB_TRANCHES) {
            stats = calculer_stats_tranche(tab, choix);
            afficher_stats_tranche(choix, &stats);
        } else if (choix == 6) {
            afficher_bonus_ages(tab);
        } else if (choix != 9) {
            printf("Choix invalide.\n");
        }
    }
}
