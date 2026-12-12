#include <stdio.h>
#include "crash_data.h"

void afficher_accident(pArbre noeud){
    if(noeud == NULL){
        printf("Accident non trouve\n");
        return;
    }
    printf("\n+==========================================+\n");
    printf("|  ACCIDENT  -  Cle : %-20lld|\n", noeud->cle);
    printf("+==========================================+\n");
    Vehicule* v = noeud->vehicule;
    int num_v = 1;
    while(v != NULL){
        /* traduction purpose */
        char* trajet = "Autre";
        if(v->purpose == -1 || v->purpose == 0) trajet = "Non renseigne";
        else if(v->purpose == 1) trajet = "Domicile-travail";
        else if(v->purpose == 2) trajet = "Domicile-ecole";
        else if(v->purpose == 3) trajet = "Courses";
        else if(v->purpose == 4) trajet = "Deplacement professionnel";
        else if(v->purpose == 5) trajet = "Loisirs";

        printf("\n  --- Vehicule %d ---\n", num_v);
        printf("  | ID vehicule : %s\n", v->id);
        printf("  | Trajet      : %s\n", trajet);

        Victime* vic = v->victime;
        int num_vic = 1;
        while(vic != NULL){
            /* traduction user_type */
            char* type_usager = "Inconnu";
            if(vic->type == 1) type_usager = "Conducteur";
            else if(vic->type == 2) type_usager = "Passager";
            else if(vic->type == 3) type_usager = "Pieton";

            /* traduction gender */
            char* sexe = "Non releve";
            if(vic->genre == 1) sexe = "Masculin";
            else if(vic->genre == 2) sexe = "Feminin";

            /* traduction severity */
            char* grav = "Inconnu";
            if(vic->gravite == 1) grav = "Indemne";
            else if(vic->gravite == 2) grav = "Tue";
            else if(vic->gravite == 3) grav = "Blesse grave";
            else if(vic->gravite == 4) grav = "Blesse leger";

            printf("  |   Victime %d : %s, %s, %d ans, %s\n",
                num_vic, type_usager, sexe, vic->age, grav);
            num_vic++;
            vic = vic->suivant;
        }
        num_v++;
        v = v->suivant;
    }
    printf("\n+==========================================+\n");
}

void lancer_menu_crash(pArbre racine){
    int choix;
    do {
        printf("\n+================================+\n");
        printf("|       MENU CRASH_DATA          |\n");
        printf("+--------------------------------+\n");
        printf("|  1. Rechercher un accident     |\n");
        printf("|  2. Hauteur de l'arbre         |\n");
        printf("|  3. Nombre de noeuds           |\n");
        printf("|  0. Quitter                    |\n");
        printf("+================================+\n");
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
