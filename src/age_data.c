#include <stdio.h>
#include "age_data.h"

int age_vers_tranche(int age) {          // converti les age en tranches//
    if (age < 0 || age > 130) {
        return -1;
    }
    if (age <= 17) {
        return 0;
    }
    if (age <= 24) {
        return 1;
    }
    if (age <= 44) {
        return 2;
    }
    if (age <= 64) {
        return 3;
    }
    if (age <= 74) {
        return 4;
    }
    return 5;
}

void init_tab_ages(TabAges *tab) {  // initialise les tranches //
    int i;

    if (tab == NULL) {
        return;
    }
    for (i = 0; i < NB_TRANCHES; i++) {
        tab->tranches[i].morts = 0;
        tab->tranches[i].blesses_graves = 0;
        tab->tranches[i].blesses_legers = 0;
        tab->tranches[i].indemnes = 0;
    }
}

void ajout_ligne_age(TabAges *tab, DonneeAge *donnee) {
    int indice;
    StatsTranche *st;

    if (tab == NULL || donnee == NULL) {
        return;
    }

    indice = age_vers_tranche(donnee->age);
    if (indice < 0) {
        return;
    }

    st = &tab->tranches[indice];

    if (donnee->gravite == 2) {
        st->morts++;
    } else if (donnee->gravite == 3) {
        st->blesses_graves++;
    } else if (donnee->gravite == 4) {
        st->blesses_legers++;
    } else if (donnee->gravite == 1) {
        st->indemnes++;
    }
}



int lire_colonne_entier(char *ligne, int col_cible, int *valeur_out) {
    int i;
    int col_actuelle;
    int signe;
    int val;
    int a_chiffre;
    if (ligne == NULL || valeur_out == NULL || col_cible < 0) {
        return 0;
    }
    i = 0;
    col_actuelle = 0;
    while (i < 1023 && ligne[i] != '\0' && col_actuelle < col_cible) {
        if (ligne[i] == ';') {
            col_actuelle++;
        }
        i++;
    }
    if (col_actuelle != col_cible || ligne[i] == '\0') {
        return 0;
    }
    while (i < 1023 && (ligne[i] == ' ' || ligne[i] == '\t')) {
        i++;
    }
    signe = 1;
    if (ligne[i] == '-') {
        signe = -1;
        i++;
    } else if (ligne[i] == '+') {
        i++;
    }
    val = 0;
    a_chiffre = 0;
    while (i < 1023 && ligne[i] >= '0' && ligne[i] <= '9') {
        val = val * 10 + (ligne[i] - '0');
        a_chiffre = 1;
        i++;
    }
    if (!a_chiffre) {
        return 0;
    }
    *valeur_out = val * signe;
    return 1;
}

int charger_csv_ages(TabAges *tab, char *nom_fichier) {
    FILE *fichier;
    char ligne[1024];
    int annee;
    int gravite;
    int naissance;
    int lignes_lues;
    int ok_year;
    int ok_grav;
    int ok_birth;
    DonneeAge donnee;
    if (tab == NULL || nom_fichier == NULL || nom_fichier[0] == '\0') {
        return -1;
    }
    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        return -1;
    }
    lignes_lues = 0;
    while (fgets(ligne, 1024, fichier) != NULL) {
        ok_year = lire_colonne_entier(ligne, 0, &annee);
        ok_grav = lire_colonne_entier(ligne, 5, &gravite);
        ok_birth = lire_colonne_entier(ligne, 7, &naissance);
        if (ok_year && ok_grav && ok_birth) {
            donnee.age = annee - naissance;
            donnee.gravite = gravite;
            ajout_ligne_age(tab, &donnee);
            lignes_lues++;
        }
    }
    if (ferror(fichier)) {
        fclose(fichier);
        return -1;
    }
    fclose(fichier);
    return lignes_lues;
}
