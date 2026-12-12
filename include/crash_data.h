#ifndef CRASH_DATA_H
#define CRASH_DATA_H

typedef struct Victime{
    int type;
    int genre;
    int gravite;
    int age;
    struct Victime* suivant;
} Victime;
typedef Victime *pVictime;

typedef struct Vehicule{
    char id[8];
    int purpose;
    Victime* victime;
    struct Vehicule* suivant;
}Vehicule;

typedef Vehicule* pVehicule;

typedef struct Arbre{
    long long cle;
    int eq;
    struct Arbre* fg;
    struct Arbre* fd;
    Vehicule* vehicule;
}Arbre;

typedef Arbre* pArbre;
typedef Arbre* pArbre;

// crash_data.c
int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);
pArbre creerArbre(long long cle);
pArbre rotationGauche(pArbre a);
pArbre rotationDroite(pArbre a);
pArbre doubleRotationGauche(pArbre a);
pArbre doubleRotationDroite(pArbre a);
pArbre equilibrerAVL(pArbre a);
pArbre insertionAVL(pArbre a, long long cle, int* h);
pArbre recherche(pArbre a, long long cle);
long long construire_cle(int annee, int collision_id);
void lire_colonne_texte(char* ligne, int num_colonne, char* resultat);
Vehicule* ajouter_vehicule(pArbre noeud, char* id_vehicule, int purpose);
void ajouter_victime(Vehicule* v, int type, int genre, int gravite, int age);
pArbre charger_crash(char* nom_fichier);
void liberer_victimes(Victime* v);
void liberer_vehicules(Vehicule* v);
void liberer_arbre(pArbre a);

// crash_stats.c
int hauteur_arbre(pArbre a);
int compter_noeuds(pArbre a);

// crash_ui.c 
void afficher_accident(pArbre noeud);
void lancer_menu_crash(pArbre racine);

#endif
