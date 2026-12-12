#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

#define TAILLE_LIGNE 1024

// Alloue un nouveau maillon d'âge et initialise ses compteurs à 0
ChainonAge *creer_chainon_age(int age) {             // cree un chainon et met les cases a 0 //
    ChainonAge *c;
    int t, g;

    c = malloc(sizeof(ChainonAge));
    if (c == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        exit(1);
    }
    c->age = age;
    for (t = 0; t < 3; t++) {
        for (g = 0; g < 3; g++) {
            c->nb[t][g] = 0;
        }
    }
    c->suivant = NULL;
    return c;
}

// Cherche le chaînon d'un âge dans la liste triée et l'insère s'il n'existe pas
ChainonAge *chainon_pour_age(ChainonAge **tete, int age) {
    ChainonAge *prec = NULL;
    ChainonAge *cour = *tete;
    ChainonAge *nouveau;

    while (cour != NULL && cour->age < age) {
        prec = cour;
        cour = cour->suivant;
    }
    if (cour != NULL && cour->age == age) {         // deja dans la liste //
        return cour;
    }
    nouveau = creer_chainon_age(age);
    nouveau->suivant = cour;
    if (prec == NULL) {                             // insertion en tete //
        *tete = nouveau;
    } else {
        prec->suivant = nouveau;
    }
    return nouveau;
}

// Extrait et convertit en entier la valeur d'une colonne CSV séparée par ';'
int lire_colonne_entier(char *ligne, int col_cible, int *valeur_out) {               // recupere un entier a la colonne col_cible (separees par ';') //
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
    while (i < 1023 && ligne[i] != '\0' && col_actuelle < col_cible) {         // on compte les ';' //
        if (ligne[i] == ';') {
            col_actuelle++;
        }
        i++;
    }
    if (col_actuelle != col_cible || ligne[i] == '\0') {
        return 0;
    }
    while (i < 1023 && (ligne[i] == ' ' || ligne[i] == '\t')) {         // on saute les espaces //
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
    if (!a_chiffre) {                // colonne vide //
        return 0;
    }
    *valeur_out = val * signe;
    return 1;
}

// Lit le CSV, filtre les données invalides et remplit la liste chaînée par âge
int charger_liste_ages(ChainonAge **tete, char *nom_fichier) {            // lit le csv et remplit la liste par age, renvoie le nb de lignes lues (-1 si fichier introuvable) //
    FILE *fichier;
    char ligne[TAILLE_LIGNE];
    int annee, type, genre, naissance, age, col_genre;
    int nb_lignes = 0;
    ChainonAge *c;

    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        return -1;
    }
    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {

        // 0: year, 4: user_type, 7: birth_year
        if (!lire_colonne_entier(ligne, 0, &annee) || !lire_colonne_entier(ligne, 4, &type) || !lire_colonne_entier(ligne, 7, &naissance)) {
            continue;
        }
        // 6: gender (autre -> 3)
        if (!lire_colonne_entier(ligne, 6, &genre)) {
            genre = 3;
        }
        if (type < 1 || type > 3) {
            continue;
        }
        age = annee - naissance;
        if (age < 0 || age > AGE_MAX) {
            continue;
        }
        if (genre == 1) {
            col_genre = 0;
        } else if (genre == 2) {
            col_genre = 1;
        } else {
            col_genre = 2;
        }
        c = chainon_pour_age(tete, age);
        c->nb[type - 1][col_genre]++;
        nb_lignes++;
    }
    fclose(fichier);
    return nb_lignes;
}

// Libère toute la mémoire allouée pour la liste chaînée des âges
void liberer_liste_ages(ChainonAge *tete) {                   // libere la liste //
    ChainonAge *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}
