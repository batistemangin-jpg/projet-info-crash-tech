#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"

// Convertit une année en index de tableau ou renvoie -1 si hors bornes
int annee_idx(int annee) {
    if (annee < ANNEE_DEBUT || annee > ANNEE_FIN) {
        return -1;
    }
    return annee - ANNEE_DEBUT;
}

// Initialise les statistiques annuelles et les pointeurs d'arbres à zéro ou NULL
void init_tab(TabAnnees *tab) {
    int i;
    if (tab == NULL) {
        return;
    }
    for (i = 0; i < NB_ANNEES; i++) {
        tab->annees[i].accidents = 0;
        tab->annees[i].morts = 0;
        tab->annees[i].blesses_graves = 0;
        tab->annees[i].blesses_legers = 0;
        tab->annees[i].indemnes = 0;
        tab->annees[i].ids_vus = NULL;
    }
}

// Comptabilise une collision unique via l'AVL et incrémente les compteurs de gravité
void ajout_ligne(TabAnnees *tab, DonneeLigne *donnee) {
    int indice;
    int h;
    StatsAnnee *stats;
    if (tab == NULL || donnee == NULL) {
        return;
    }
    indice = annee_idx(donnee->annee);
    if (indice < 0) {
        return;
    }
    stats = &tab->annees[indice];
    if (recherche(stats->ids_vus, (long long)donnee->id_collision) == NULL) {
        h = 0;
        stats->ids_vus = insertionAVL(stats->ids_vus, (long long)donnee->id_collision, &h);
        stats->accidents++;
    }
    if (donnee->gravite == 2) {
        stats->morts++;
    } else if (donnee->gravite == 3) {
        stats->blesses_graves++;
    } else if (donnee->gravite == 4) {
        stats->blesses_legers++;
    } else if (donnee->gravite == 1) {
        stats->indemnes++;
    }
}


#define TAILLE_LIGNE 300
#define ENTETE "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose"

// Vérifie si une chaîne commence par un préfixe donné
int commence_par(char *ligne, char *debut)
{
    int i = 0;

    while (debut[i] != '\0' && ligne[i] == debut[i]) {
        i++;
    }
    if (debut[i] == '\0') {
        return 1;
    }
    return 0;
}

// Extrait et valide un entier positif à l'index de colonne CSV demandé
int champ_numero(char *ligne, int numero)
{
    int i = 0;
    int compteur = 0;
    int nb_chiffres = 0;
    int resultat = 0;

    while (compteur < numero && ligne[i] != '\0') {
        if (ligne[i] == ';') {
            compteur++;
        }
        i++;
    }
    if (compteur < numero) {
        return -1;
    }
    while (ligne[i] >= '0' && ligne[i] <= '9' && nb_chiffres < 9) {
        resultat = resultat * 10 + (ligne[i] - '0');
        nb_chiffres++;
        i++;
    }
    if (nb_chiffres == 0) {
        return -1;
    }
    if (ligne[i] != ';' && ligne[i] != '\0' && ligne[i] != '\n' && ligne[i] != '\r') {
        return -1;
    }
    return resultat;
}

// Valide et charge le fichier CSV dans le tableau des statistiques annuelles
int lire_fichier_year(char *chemin, TabAnnees *tab)
{
    FILE *fichier;
    char ligne[TAILLE_LIGNE];
    DonneeLigne donnee;
    int numero = 1;
    int taille;
    int annee;
    int id;
    int erreur = 0;

    if (chemin == NULL || tab == NULL) {
        printf("Erreur : parametre invalide.\n");
        return -1;
    }
    fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", chemin);
        return -1;
    }
    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : le fichier est vide.\n");
        erreur = 1;
    } else if (commence_par(ligne, ENTETE) == 0) {
        printf("Erreur : la premiere ligne du fichier est incorrecte.\n");
        erreur = 1;
    }
    while (erreur == 0 && fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        numero++;
        if (ligne[0] != '\n' && ligne[0] != '\r') {
            taille = 0;
            while (ligne[taille] != '\0') {
                taille++;
            }
            if (taille == TAILLE_LIGNE - 1 && ligne[taille - 1] != '\n') {
                printf("Erreur (ligne %d) : ligne trop longue.\n", numero);
                erreur = 1;
            } else {
                annee = champ_numero(ligne, 0);
                id = champ_numero(ligne, 1);
                if (annee < ANNEE_DEBUT || annee > ANNEE_FIN) {
                    printf("Erreur (ligne %d) : annee invalide.\n", numero);
                    erreur = 1;
                } else if (id < 0) {
                    printf("Erreur (ligne %d) : collision_id invalide.\n", numero);
                    erreur = 1;
                } else {
                    donnee.annee = annee;
                    donnee.id_collision = id;
                    donnee.gravite = champ_numero(ligne, 5);
                    ajout_ligne(tab, &donnee);
                }
            }
        }
    }
    fclose(fichier);
    if (erreur == 1) {
        return -1;
    }
    return 0;
}
