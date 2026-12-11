#ifndef CRASH_DATA_H
#define CRASH_DATA_H

typedef struct VictimeCrash {
    unsigned char type_usager;
    unsigned char genre;
    short age;
    unsigned char gravite;
    struct VictimeCrash *suivant;
} VictimeCrash;

typedef struct VehiculeCrash {
    char id_vehicule[16];
    short trajet;
    VictimeCrash *victimes;
    struct VehiculeCrash *suivant;
} VehiculeCrash;

typedef struct NoeudAccident {
    long long cle;
    short annee;
    long id_collision;
    int hauteur;
    VehiculeCrash *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droite;
} NoeudAccident;

typedef struct {
    NoeudAccident *racine;
    long nb_accidents;
    long nb_lignes;
} ArbreCrashes;

typedef struct {
    int nb_vehicules;
    int nb_victimes;
    int nb_tues;
    int nb_blesses_graves;
    int nb_blesses_legers;
    int nb_indemnes;
} StatsAccident;

/* Module DATA */
void init_arbre_crashes(ArbreCrashes *arbre);
long long construire_cle_accident(int annee, long id_collision);
int charger_csv_crashes(ArbreCrashes *arbre, char *nom_fichier);
void liberer_arbre_crashes(ArbreCrashes *arbre);

/* Module STATS */
NoeudAccident *rechercher_accident(NoeudAccident *racine, long long cle);
StatsAccident calculer_stats_accident(NoeudAccident *acc);

/* Module UI */
void vider_buffer_crash(void);
void afficher_accident(NoeudAccident *acc);
void lancer_menu_crash(ArbreCrashes *arbre);

#endif
