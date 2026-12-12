#include <stdio.h>
#include "age_data.h"

// Vide le buffer d'entrée jusqu'au retour à la ligne avec garde anti-boucle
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

// Demande et valide la saisie d'un entier compris entre min et max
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

// Affiche la pyramide des âges filtrée avec pourcentages et barres
void afficher_pyramide(ChainonAge *tete, int type, int genre) {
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
    printf("\n+=====================================================+\n");
    printf("|          PYRAMIDE DES AGES (%lu victimes)\n", total);
    printf("+-----------------------------------------------------+\n");
    printf("|  Age    | Nombre  |   %%    | Graphique\n");
    printf("+-----------------------------------------------------+\n");
    for (c = tete; c != NULL; c = c->suivant) {
        nb = compter_filtre_age(c, type, genre);
        if (nb == 0) {
            continue;
        }
        pct = 100.0 * nb / total;
        barres = (int)(pct * 10);
        if (barres > 50) {
            barres = 50;
        }
        printf("| %3d ans | %7u | %5.2f%% | ", c->age, nb, pct);
        for (i = 0; i < barres; i++) {
            putchar('-');
        }
        putchar('\n');
    }
    printf("+=====================================================+\n");
}

// Lance la boucle interactive de filtrage et d'affichage des âges
void lancer_menu_age(ChainonAge *tete) {
    int genre, type, encore;
    do {
        printf("\n+================================+\n");
        printf("|        MENU AGE_DATA           |\n");
        printf("+================================+\n");
        genre = lire_entier_borne("  Genre  (0=tous, 1=homme, 2=femme, 3=autre) : ", 0, 3);
        type = lire_entier_borne("  Usager (0=tous, 1=conducteur, 2=passager, 3=pieton) : ", 0, 3);
        afficher_pyramide(tete, type, genre);
        encore = lire_entier_borne("\nNouvelle recherche ? 1 = oui, 0 = quitter : ", 0, 1);
    } while (encore == 1);
}
