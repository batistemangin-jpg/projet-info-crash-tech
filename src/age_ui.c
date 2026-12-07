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

int lire_entier_borne(char *message, int min, int max) {
    int valeur, retour;

    while (1) {
        printf("%s", message);
        retour = scanf("%d", &valeur);
        if (retour == EOF) {
            return min;
        }
        if (retour == 1 && valeur >= min && valeur <= max) {
            vider_buffer_age();
            return valeur;
        }
        vider_buffer_age();
        printf("Saisie invalide : entrez un entier entre %d et %d.\n", min, max);
    }
}

void afficher_pyramide(ChainonAge *tete, int type, int genre, int vue) {
    unsigned long total;
    unsigned int nb;
    double pct;
    int barres, i;
    ChainonAge *c;

    total = total_filtre_age(tete, type, genre);
    if (total == 0) {
        printf("\nAucune donnee pour ces filtres.\n");
        return;
    }
    printf("\n=== PYRAMIDE DES AGES (%lu victimes) ===\n", total);
    for (c = tete; c != NULL; c = c->suivant) {
        nb = compter_filtre_age(c, type, genre);
        if (nb == 0) {
            continue;
        }
        pct = 100.0 * nb / total;
        barres = (int)(pct * 10);
        if (barres > 60) {
            barres = 60;
        }
        printf("%3d ans | %7u | %5.2f%% | ", c->age, nb, pct);
        for (i = 0; i < barres; i++) {
            putchar('-');
        }
        if (vue == 1) {
            printf("  [cond:%u pass:%u piet:%u]",
                   compter_filtre_age(c, 1, genre),
                   compter_filtre_age(c, 2, genre),
                   compter_filtre_age(c, 3, genre));
        } else if (vue == 2) {
            printf("  [hommes:%u femmes:%u autres:%u]",
                   compter_filtre_age(c, type, 1),
                   compter_filtre_age(c, type, 2),
            ur ajouter un simple putchar('\n').       compter_filtre_age(c, type, 3));
        }
        putchar('\n');
    }
}

void lancer_menu_age(ChainonAge *tete) {
    int genre, type, vue, encore;

    do {
        printf("\n=== MENU AGE_DATA ===\n");
        genre = lire_entier_borne("Genre : 0 = tous, 1 = homme, 2 = femme, 3 = autre : ", 0, 3);
        type = lire_entier_borne("Usager : 0 = tous, 1 = conducteur, 2 = passager, 3 = pieton : ", 0, 3);
        vue = lire_entier_borne("Detail : 0 = aucun, 1 = par type d'usager, 2 = par genre : ", 0, 2);
        afficher_pyramide(tete, type, genre, vue);
        encore = lire_entier_borne("\nNouvelle recherche ? 1 = oui, 0 = quitter : ", 0, 1);
    } while (encore == 1);
}
