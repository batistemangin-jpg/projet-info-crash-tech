#include <stdio.h>
#include <stdlib.h>
#include <string.>
#include "crash_data.h"


int max2(int a, int b){
    if( a > b){
        return a;
    }
    return b;
}

int min2(int a, int b){
    if( a < b){
        return a;
    }
    return b;
}

int min3(int a, int b , int c){
    if(min2(a,b) < c){
        return min2(a,b);
    }
        return c;
}

int max3(int a, int b, int c){
     if(max2(a,b) > c){
        return max2(a,b);
    }
    return c;
}


pArbre creerArbre(long long cle){
    pArbre nouveau = (pArbre)malloc(sizeof(Arbre));
    if ( nouveau == NULL ){
        exit(EXIT_FAILURE);
    }
    nouveau->cle = cle;
    nouveau->eq = 0;
    nouveau->fd = NULL;
    nouveau->fd = NULL;
    nouveau->vehicule = NULL;
    return nouveau;
}


pArbre rotationGauche(pArbre a){
    pArbre pivot = a->fd;
    int eq_a = a->eq;
    int eq_p = pivot->eq;
    a->fd = pivot->fg;
    pivot->fg = a;
    a->eq = eq_a - max2(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    return pivot;
}

pArbre rotationDroite(pArbre a){
    pArbre pivot = a->fg;
    int eq_a = a->eq;
    int eq_p = pivot->eq;
    a->fg = pivot->fd;
    pivot->fd = a;
    a->eq = eq_a - min2(eq_p, 0) + 1;
    pivot->eq = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);
    return pivot;
}

pArbre doubleRotationGauche(pArbre a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

pArbre doubleRotationDroite(pArbre a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

pArbre equilibrerAVL(pArbre a){
    if (a->eq >= 2){
        if (a->fd->eq >= 0){
            return rotationGauche(a);
        } else {
            return doubleRotationGauche(a);
        }
    }
    if (a->eq <= -2){
        if (a->fg->eq <= 0){
            return rotationDroite(a);
        } else {
            return doubleRotationDroite(a);
        }
    }
    return a;
}

pArbre insertionAVL(pArbre a, long long cle, int *h){
    if (a == NULL){
        *h = 1;
        return creerArbre(cle);
    }
    else if (cle < a->cle){
        a->fg = insertionAVL(a->fg, cle, h);
        *h = -*h;
    }
    else if (cle > a->cle){
        a->fd = insertionAVL(a->fd, cle, h);
    }
    else{ 
        *h = 0;
        return a;
    }
    if (*h != 0){
        a->eq += *h;
        a = equilibrerAVL(a);
        *h = (a->eq == 0) ? 0 : 1;
    }
    return a;
}

pArbre recherche(pArbre a, long long cle){
    if (a == NULL){
        return NULL;
    }
    if (cle == a->cle){
        return a;
    }
    if (cle < a->cle){
        return recherche(a->fg, cle);
    }
    return recherche(a->fd, cle);
}

long long construire_cle(int annee, int collision_id){
    long long cle;
    cle = (long long)annee * 100000000LL + (long long)collision_id;
    return cle;
}


int lire_colonne_texte(char *ligne, int col_cible, char *dest, int taille_max){
    int i = 0;
    int col = 0;
    int j = 0;
    if (ligne == NULL || dest == NULL || col_cible < 0){
        return 0;
    }
    while (i < 1023 && ligne[i] != '\0' && col < col_cible){
        if (ligne[i] == ';'){
            col++;
        }
        i++;
    }
    if (col != col_cible || ligne[i] == '\0'){
        return 0;
    }
    while (i < 1023 && ligne[i] != ';' && ligne[i] != '\n' &&
           ligne[i] != '\r' && ligne[i] != '\0' && j < taille_max - 1){
        dest[j] = ligne[i];
        j++;
        i++;
    }
    dest[j] = '\0';
    if (j == 0){
        return 0;
    }
    return 1;
}

pVehicule ajouter_vehicule(pArbre noeud, char *id_vehicule, int purpose){
    pVehicule v = noeud->vehicule;
    pVehicule nouveau;
    while( v != NULL ){
            if (strcmp(v->id, id_vehicule) == 0){
                return v;
            }
        v = v->suivant;
    }
    nouveau = (pVehicule)malloc(siezof(Vehicule));
    if( nouveau == NULL ){
        printf("Erreur lors de allocation vehicule");
    }
    strncpy( nouveau-> id, id_vehicule, 7);
    nouveau->id[7] = '\0';
    nouveau->purpose = purpose;
    nouveau->victime = NULL;
    nouveau->suivant = noeud->vehicule;
    noeud->vehicule = nouveau;
    return nouveau;
}
pVictime ajouter_victime(pVehicule v, int type, int genre, int gravite, int age){
    Victime* nouvelle = (Victime*)malloc(sizeof(Victime));
    if(nouvelle == NULL){
        printf("Erreur allocation victime\n");
        return;
    }
    nouvelle->type = type;
    nouvelle->genre = genre;
    nouvelle->gravite = gravite;
    nouvelle->age = age;
    nouvelle->suivant = v->victime;
    v->victime = nouvelle;
}
pArbre charger_crash(char* nom_fichier){
    FILE* fichier = fopen(nom_fichier, "r");
    if(fichier == NULL){
        printf("erreur lors de l'ouverture du fichier");
        return NULL;
    }
    char ligne[512];
    pArbre racine = NULL;
    int h = 0;
    fgets(ligne, 512, fichier); 
    
}
