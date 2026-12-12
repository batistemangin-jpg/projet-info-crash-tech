#include <stdio.h>
#include "crash_data.h"

void afficher_accident(pArbre noeud){
    if(noeud == NULL){
        printf("Accident non trouve\n");
        return;
    }
    printf("=== Accident cle : %lld ===\n", noeud->cle);
    Vehicule* v = noeud->vehicule;
    int num_v = 1;
    while(v != NULL){
        printf("  Vehicule %d : id=%s, purpose=%d\n", num_v, v->id, v->purpose);
        Victime* vic = v->victime;
        int num_vic = 1;
        while(vic != NULL){
            printf("    Victime %d : type=%d, genre=%d, gravite=%d, age=%d\n",
                num_vic, vic->type, vic->genre, vic->gravite, vic->age);
            num_vic++;
            vic = vic->suivant;
        }
        num_v++;
        v = v->suivant;
    }
}

void lancer_menu_crash(pArbre racine){
    int choix;
    do {
        printf("\n--- Menu CRASH_DATA ---\n");
        printf("1. Rechercher un accident\n");
        printf("2. Hauteur de l'arbre\n");
        printf("3. Nombre de noeuds\n");
        printf("0. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch(choix){
            case 1: {
                int annee, collision_id;
                printf("Annee : ");
                scanf("%d", &annee);
                printf("Collision ID : ");
                scanf("%d", &collision_id);
                long long cle = construire_cle(annee, collision_id);
                pArbre noeud = recherche(racine, cle);
                afficher_accident(noeud);
                break;
            }
            case 2:
                printf("Hauteur de l'arbre : %d\n", hauteur_arbre(racine));
                break;
            case 3:
                printf("Nombre de noeuds : %d\n", compter_noeuds(racine));
                break;
            case 0:
                printf("Retour au menu principal\n");
                break;
            default:
                printf("Choix invalide\n");
                break;
        }
    } while(choix != 0);
}
