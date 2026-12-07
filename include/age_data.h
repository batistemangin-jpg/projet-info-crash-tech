#ifndef AGE_DATA_H
#define AGE_DATA_H

#define AGE_MAX 120

typedef struct ChainonAge {
    int age;
    unsigned int nb[3][3];
    struct ChainonAge *suivant;
} ChainonAge;

ChainonAge *creer_chainon_age(int age);
ChainonAge *chainon_pour_age(ChainonAge **tete, int age);
int lire_colonne_entier(char *ligne, int col_cible, int *valeur_out);
int charger_liste_ages(ChainonAge **tete, char *nom_fichier);
void liberer_liste_ages(ChainonAge *tete);

unsigned int compter_filtre_age(ChainonAge *c, int type, int genre);
unsigned long total_filtre_age(ChainonAge *tete, int type, int genre);

void vider_buffer_age(void);
int lire_entier_borne(char *message, int min, int max);
void afficher_pyramide(ChainonAge *tete, int type, int genre, int vue);
void lancer_menu_age(ChainonAge *tete);

#endif
