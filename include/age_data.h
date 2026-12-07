#ifndef AGE_DATA_H
#define AGE_DATA_H

#define NB_TRANCHES 6
typedef struct ChainonAge {
    int age;                      
    unsigned int nb[3][3]; 
    struct ChainonAge *suivant;      
} ChainonAge;
typedef struct {
    int age;
    int gravite;
} DonneeAge;

typedef struct {
    unsigned int morts;
    unsigned int blesses_graves;
    unsigned int blesses_legers;
    unsigned int indemnes;
} StatsTranche;

typedef struct {
    StatsTranche tranches[NB_TRANCHES];
} TabAges;

/* Initialisation et chargement CSV */
int age_vers_tranche(int age);
void init_tab_ages(TabAges *tab);
void ajout_ligne_age(TabAges *tab, DonneeAge *donnee);
int lire_colonne_entier(char *ligne, int col_cible, int *valeur_out);
int charger_csv_ages(TabAges *tab, char *nom_fichier);

/* Calculs et bonus */
StatsTranche calculer_stats_tranche(TabAges *tab, int tranche);
unsigned int total_victimes_tranche(StatsTranche *st);
unsigned int valeur_critere_age(StatsTranche *st, int critere);
int tranche_plus_touchee(TabAges *tab, int critere);
int tranche_moins_touchee(TabAges *tab, int critere);

/* Affichage et menu */
void vider_buffer_age(void);
void afficher_nom_tranche(int tranche);
void afficher_stats_tranche(int tranche, StatsTranche *st);
void afficher_bonus_ages(TabAges *tab);
void lancer_menu_age(TabAges *tab);

#endif
