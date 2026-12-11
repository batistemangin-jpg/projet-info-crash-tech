#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash_data.h"

#define TAILLE_LIGNE_CRASH 1024

int hauteur_noeud_crash(NoeudAccident *n) {
    if (n == NULL) {
        return 0;
    }
    return n->hauteur;
}

int max_int_crash(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int equilibre_noeud_crash(NoeudAccident *n) {
    if (n == NULL) {
        return 0;
    }
    return hauteur_noeud_crash(n->gauche) - hauteur_noeud_crash(n->droite);
}

long long construire_cle_accident(int annee, long id_collision) {
    return (long long)annee * 1000000000LL + (long long)id_collision;
}

NoeudAccident *rotation_droite_crash(NoeudAccident *y) {
    NoeudAccident *x;
    NoeudAccident *t2;

    if (y == NULL || y->gauche == NULL) {
        return y;
    }

    x = y->gauche;
    t2 = x->droite;

    x->droite = y;
    y->gauche = t2;

    y->hauteur = max_int_crash(hauteur_noeud_crash(y->gauche), hauteur_noeud_crash(y->droite)) + 1;
    x->hauteur = max_int_crash(hauteur_noeud_crash(x->gauche), hauteur_noeud_crash(x->droite)) + 1;

    return x;
}

NoeudAccident *rotation_gauche_crash(NoeudAccident *x) {
    NoeudAccident *y;
    NoeudAccident *t2;

    if (x == NULL || x->droite == NULL) {
        return x;
    }

    y = x->droite;
    t2 = y->gauche;

    y->gauche = x;
    x->droite = t2;

    x->hauteur = max_int_crash(hauteur_noeud_crash(x->gauche), hauteur_noeud_crash(x->droite)) + 1;
    y->hauteur = max_int_crash(hauteur_noeud_crash(y->gauche), hauteur_noeud_crash(y->droite)) + 1;

    return y;
}

VictimeCrash *creer_victime_crash(int type_usager, int genre, int age, int gravite) {
    VictimeCrash *v;

    v = malloc(sizeof(VictimeCrash));
    if (v == NULL) {
        return NULL;
    }

    v->type_usager = (unsigned char)type_usager;
    v->genre = (unsigned char)genre;
    v->age = (short)age;
    v->gravite = (unsigned char)gravite;
    v->suivant = NULL;
    return v;
}

VehiculeCrash *creer_vehicule_crash(char *id_vehicule, int trajet) {
    VehiculeCrash *veh;
    int i;

    veh = malloc(sizeof(VehiculeCrash));
    if (veh == NULL) {
        return NULL;
    }

    i = 0;
    while (i < 15 && id_vehicule[i] != '\0') {
        veh->id_vehicule[i] = id_vehicule[i];
        i++;
    }
    veh->id_vehicule[i] = '\0';

    veh->trajet = (short)trajet;
    veh->victimes = NULL;
    veh->suivant = NULL;
    return veh;
}

NoeudAccident *creer_noeud_accident(long long cle, int annee, long id_collision) {
    NoeudAccident *acc;

    acc = malloc(sizeof(NoeudAccident));
    if (acc == NULL) {
        return NULL;
    }

    acc->cle = cle;
    acc->annee = (short)annee;
    acc->id_collision = id_collision;
    acc->hauteur = 1;
    acc->vehicules = NULL;
    acc->gauche = NULL;
    acc->droite = NULL;
    return acc;
}

int ajouter_victime_vehicule(VehiculeCrash *veh, int type_usager, int genre, int age, int gravite) {
    VictimeCrash *nouvelle;
    VictimeCrash *courante;
    int garde;

    if (veh == NULL) {
        return 0;
    }

    nouvelle = creer_victime_crash(type_usager, genre, age, gravite);
    if (nouvelle == NULL) {
        return 0;
    }

    if (veh->victimes == NULL) {
        veh->victimes = nouvelle;
        return 1;
    }

    courante = veh->victimes;
    garde = 0;
    while (courante->suivant != NULL && garde < 100000) {
        courante = courante->suivant;
        garde++;
    }
    courante->suivant = nouvelle;
    return 1;
}

VehiculeCrash *obtenir_ou_creer_vehicule(NoeudAccident *acc, char *id_vehicule, int trajet) {
    VehiculeCrash *courant;
    VehiculeCrash *dernier;
    int garde;

    if (acc == NULL) {
        return NULL;
    }

    courant = acc->vehicules;
    dernier = NULL;
    garde = 0;

    while (courant != NULL && garde < 100000) {
        if (strcmp(courant->id_vehicule, id_vehicule) == 0) {
            return courant;
        }
        dernier = courant;
        courant = courant->suivant;
        garde++;
    }

    courant = creer_vehicule_crash(id_vehicule, trajet);
    if (courant == NULL) {
        return NULL;
    }

    if (dernier == NULL) {
        acc->vehicules = courant;
    } else {
        dernier->suivant = courant;
    }

    return courant;
}

NoeudAccident *inserer_avl_accident(NoeudAccident *noeud, long long cle, int annee,
                                    long id_collision, char *id_vehicule, int trajet,
                                    int type_usager, int genre, int age, int gravite,
                                    int *erreur_mem, int *nouvel_accident) {
    VehiculeCrash *veh;
    int eq;

    if (noeud == NULL) {
        noeud = creer_noeud_accident(cle, annee, id_collision);
        if (noeud == NULL) {
            *erreur_mem = 1;
            return NULL;
        }
        *nouvel_accident = 1;
        veh = obtenir_ou_creer_vehicule(noeud, id_vehicule, trajet);
        if (!ajouter_victime_vehicule(veh, type_usager, genre, age, gravite)) {
            *erreur_mem = 1;
        }
        return noeud;
    }

    if (cle < noeud->cle) {
        noeud->gauche = inserer_avl_accident(noeud->gauche, cle, annee, id_collision,
                                             id_vehicule, trajet, type_usager, genre,
                                             age, gravite, erreur_mem, nouvel_accident);
    } else if (cle > noeud->cle) {
        noeud->droite = inserer_avl_accident(noeud->droite, cle, annee, id_collision,
                                             id_vehicule, trajet, type_usager, genre,
                                             age, gravite, erreur_mem, nouvel_accident);
    } else {
        veh = obtenir_ou_creer_vehicule(noeud, id_vehicule, trajet);
        if (!ajouter_victime_vehicule(veh, type_usager, genre, age, gravite)) {
            *erreur_mem = 1;
        }
        return noeud;
    }

    if (*erreur_mem) {
        return noeud;
    }

    noeud->hauteur = max_int_crash(hauteur_noeud_crash(noeud->gauche), hauteur_noeud_crash(noeud->droite)) + 1;
    eq = equilibre_noeud_crash(noeud);

    if (eq > 1 && cle < noeud->gauche->cle) {
        return rotation_droite_crash(noeud);
    }
    if (eq < -1 && cle > noeud->droite->cle) {
        return rotation_gauche_crash(noeud);
    }
    if (eq > 1 && cle > noeud->gauche->cle) {
        noeud->gauche = rotation_gauche_crash(noeud->gauche);
        return rotation_droite_crash(noeud);
    }
    if (eq < -1 && cle < noeud->droite->cle) {
        noeud->droite = rotation_droite_crash(noeud->droite);
        return rotation_gauche_crash(noeud);
    }

    return noeud;
}

int extraire_champ_crash(char *ligne, int col_cible, char *sortie, int taille_max) {
    int i;
    int col;
    int j;

    if (ligne == NULL || sortie == NULL || col_cible < 0 || taille_max <= 1) {
        return 0;
    }

    i = 0;
    col = 0;
    while (i < TAILLE_LIGNE_CRASH - 1 && ligne[i] != '\0' && col < col_cible) {
        if (ligne[i] == ';') {
            col++;
        }
        i++;
    }

    if (col != col_cible) {
        return 0;
    }

    while (i < TAILLE_LIGNE_CRASH - 1 && (ligne[i] == ' ' || ligne[i] == '\t')) {
        i++;
    }

    j = 0;
    while (i < TAILLE_LIGNE_CRASH - 1 && j < taille_max - 1 && ligne[i] != '\0' &&
           ligne[i] != ';' && ligne[i] != '\n' && ligne[i] != '\r') {
        sortie[j] = ligne[i];
        i++;
        j++;
    }
    sortie[j] = '\0';

    while (j > 0 && (sortie[j - 1] == ' ' || sortie[j - 1] == '\t')) {
        j--;
        sortie[j] = '\0';
    }

    return (j > 0);
}

int parser_long_crash(char *txt, long *val_out) {
    int i;
    int signe;
    long val;
    int a_chiffre;

    if (txt == NULL || val_out == NULL || txt[0] == '\0') {
        return 0;
    }

    i = 0;
    signe = 1;
    if (txt[0] == '-') {
        signe = -1;
        i = 1;
    } else if (txt[0] == '+') {
        i = 1;
    }

    val = 0;
    a_chiffre = 0;
    while (i < 63 && txt[i] >= '0' && txt[i] <= '9') {
        val = val * 10L + (long)(txt[i] - '0');
        a_chiffre = 1;
        i++;
    }

    if (!a_chiffre) {
        return 0;
    }

    *val_out = val * (long)signe;
    return 1;
}

void init_arbre_crashes(ArbreCrashes *arbre) {
    if (arbre == NULL) {
        return;
    }
    arbre->racine = NULL;
    arbre->nb_accidents = 0;
    arbre->nb_lignes = 0;
}

int charger_csv_crashes(ArbreCrashes *arbre, char *nom_fichier) {
    FILE *fichier;
    char ligne[TAILLE_LIGNE_CRASH];
    char champ[64];
    long val_tmp;
    int annee;
    long id_collision;
    char id_vehicule[16];
    int type_usager;
    int gravite;
    int genre;
    int naissance;
    int trajet;
    int age;
    long long cle;
    int erreur_mem;
    int nouvel_accident;
    int ok;

    if (arbre == NULL || nom_fichier == NULL || nom_fichier[0] == '\0') {
        printf("Erreur : parametres invalides pour le chargement CRASH_DATA.\n");
        return -1;
    }

    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", nom_fichier);
        return -1;
    }

    erreur_mem = 0;

    while (fgets(ligne, TAILLE_LIGNE_CRASH, fichier) != NULL) {
        ok = 1;

        if (!extraire_champ_crash(ligne, 0, champ, 64) || !parser_long_crash(champ, &val_tmp)) {
            ok = 0;
        }
        annee = (int)val_tmp;

        if (ok && (!extraire_champ_crash(ligne, 1, champ, 64) || !parser_long_crash(champ, &id_collision))) {
            ok = 0;
        }

        if (ok && !extraire_champ_crash(ligne, 2, id_vehicule, 16)) {
            strcpy(id_vehicule, "0");
        }

        if (ok && (!extraire_champ_crash(ligne, 4, champ, 64) || !parser_long_crash(champ, &val_tmp))) {
            ok = 0;
        }
        type_usager = (int)val_tmp;

        if (ok && (!extraire_champ_crash(ligne, 5, champ, 64) || !parser_long_crash(champ, &val_tmp))) {
            ok = 0;
        }
        gravite = (int)val_tmp;

        if (ok && (!extraire_champ_crash(ligne, 6, champ, 64) || !parser_long_crash(champ, &val_tmp))) {
            val_tmp = 0;
        }
        genre = (int)val_tmp;

        if (ok && (!extraire_champ_crash(ligne, 7, champ, 64) || !parser_long_crash(champ, &val_tmp))) {
            ok = 0;
        }
        naissance = (int)val_tmp;

        if (ok && (!extraire_champ_crash(ligne, 8, champ, 64) || !parser_long_crash(champ, &val_tmp))) {
            val_tmp = 0;
        }
        trajet = (int)val_tmp;

        if (ok) {
            age = annee - naissance;
            if (age < 0 || age > 120) {
                age = -1;
            }
            cle = construire_cle_accident(annee, id_collision);
            nouvel_accident = 0;
            arbre->racine = inserer_avl_accident(arbre->racine, cle, annee, id_collision,
                                                 id_vehicule, trajet, type_usager, genre,
                                                 age, gravite, &erreur_mem, &nouvel_accident);
            if (erreur_mem) {
                printf("Erreur : allocation memoire impossible.\n");
                fclose(fichier);
                return -1;
            }
            if (nouvel_accident) {
                arbre->nb_accidents++;
            }
            arbre->nb_lignes++;
        }
    }

    if (ferror(fichier)) {
        printf("Erreur : lecture interrompue sur le fichier '%s'.\n", nom_fichier);
        fclose(fichier);
        return -1;
    }

    fclose(fichier);
    return 0;
}

void liberer_victimes_crash(VictimeCrash *vic) {
    VictimeCrash *suiv;
    int garde;

    garde = 0;
    while (vic != NULL && garde < 100000) {
        suiv = vic->suivant;
        free(vic);
        vic = suiv;
        garde++;
    }
}

void liberer_vehicules_crash(VehiculeCrash *veh) {
    VehiculeCrash *suiv;
    int garde;

    garde = 0;
    while (veh != NULL && garde < 100000) {
        suiv = veh->suivant;
        liberer_victimes_crash(veh->victimes);
        free(veh);
        veh = suiv;
        garde++;
    }
}

void liberer_noeuds_crash(NoeudAccident *noeud) {
    if (noeud == NULL) {
        return;
    }
    liberer_noeuds_crash(noeud->gauche);
    liberer_noeuds_crash(noeud->droite);
    liberer_vehicules_crash(noeud->vehicules);
    free(noeud);
}

void liberer_arbre_crashes(ArbreCrashes *arbre) {
    if (arbre == NULL) {
        return;
    }
    liberer_noeuds_crash(arbre->racine);
    arbre->racine = NULL;
    arbre->nb_accidents = 0;
    arbre->nb_lignes = 0;
}
