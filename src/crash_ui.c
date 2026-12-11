#include <stdio.h>
#include "crash_data.h"

void vider_buffer_crash(void) {
    int c;
    int garde;

    garde = 0;
    while (garde < 4096) {
        c = getchar();
        if (c == '\n' || c == EOF) {
            break;
        }
        garde++;
    }
}

void afficher_trajet_crash(int trajet) {
    if (trajet == 1) {
        printf("Domicile - travail");
    } else if (trajet == 2) {
        printf("Domicile - ecole");
    } else if (trajet == 3) {
        printf("Courses");
    } else if (trajet == 4) {
        printf("Deplacement professionnel");
    } else if (trajet == 5) {
        printf("Loisirs");
    } else if (trajet >= 6) {
        printf("Autres");
    } else {
        printf("Non renseigne");
    }
}

void afficher_type_usager_crash(int type_usager) {
    if (type_usager == 1) {
        printf("Conducteur");
    } else if (type_usager == 2) {
        printf("Passager");
    } else if (type_usager == 3) {
        printf("Pieton");
    } else {
        printf("Autre");
    }
}

void afficher_genre_crash(int genre) {
    if (genre == 1) {
        printf("Masculin");
    } else if (genre == 2) {
        printf("Feminin");
    } else {
        printf("Non releve");
    }
}

void afficher_gravite_crash(int gravite) {
    if (gravite == 1) {
        printf("Indemne");
    } else if (gravite == 2) {
        printf("Tue");
    } else if (gravite == 3) {
        printf("Blesse grave");
    } else if (gravite == 4) {
        printf("Blesse leger");
    } else {
        printf("Inconnue");
    }
}

void afficher_accident(NoeudAccident *acc) {
    StatsAccident st;
    VehiculeCrash *veh;
    VictimeCrash *vic;
    int num_veh;
    int num_vic;
    int garde_veh;
    int garde_vic;

    if (acc == NULL) {
        printf("Aucun accident trouve pour cette annee et cet ID.\n");
        return;
    }

    st = calculer_stats_accident(acc);

    printf("\n=== RECAPITULATIF ACCIDENT ===\n");
    printf("Annee        : %d\n", (int)acc->annee);
    printf("Collision ID : %ld\n", acc->id_collision);
    printf("Vehicules    : %d | Victimes : %d\n", st.nb_vehicules, st.nb_victimes);
    printf("Gravites     : %d tues, %d blesses graves, %d blesses legers, %d indemnes\n",
           st.nb_tues, st.nb_blesses_graves, st.nb_blesses_legers, st.nb_indemnes);

    veh = acc->vehicules;
    num_veh = 1;
    garde_veh = 0;

    while (veh != NULL && garde_veh < 100000) {
        printf("\n--- Vehicule #%d (ID : %s) ---\n", num_veh, veh->id_vehicule);
        printf("Type de trajet : ");
        afficher_trajet_crash((int)veh->trajet);
        printf(" (%d)\n", (int)veh->trajet);

        vic = veh->victimes;
        num_vic = 1;
        garde_vic = 0;

        if (vic == NULL) {
            printf("  Aucune victime enregistree.\n");
        }

        while (vic != NULL && garde_vic < 100000) {
            printf("  Victime #%d : ", num_vic);
            afficher_type_usager_crash((int)vic->type_usager);
            printf(" | Genre : ");
            afficher_genre_crash((int)vic->genre);
            printf(" | Age : ");
            if (vic->age >= 0) {
                printf("%d ans", (int)vic->age);
            } else {
                printf("Inconnu");
            }
            printf(" | Severite : ");
            afficher_gravite_crash((int)vic->gravite);
            printf("\n");

            vic = vic->suivant;
            num_vic++;
            garde_vic++;
        }

        veh = veh->suivant;
        num_veh++;
        garde_veh++;
    }
}

void lancer_menu_crash(ArbreCrashes *arbre) {
    int action;
    int annee;
    long id_collision;
    long long cle;
    NoeudAccident *trouve;
    int essais;

    if (arbre == NULL) {
        printf("Erreur : structure CRASH_DATA non initialisee.\n");
        return;
    }

    printf("\nBase chargee : %ld accidents (%ld lignes traitees).\n",
           arbre->nb_accidents, arbre->nb_lignes);

    action = 1;
    essais = 0;

    while (action != 0 && essais < 50) {
        printf("\n=== MENU CRASH_DATA ===\n");
        printf("1. Rechercher un accident (annee + collision_id)\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (scanf("%d", &action) != 1) {
            printf("Saisie invalide.\n");
            vider_buffer_crash();
            action = -1;
            essais++;
            continue;
        }
        vider_buffer_crash();

        if (action == 0) {
            break;
        }

        if (action != 1) {
            printf("Choix invalide.\n");
            essais++;
            continue;
        }

        printf("Annee de l'accident : ");
        if (scanf("%d", &annee) != 1) {
            printf("Annee invalide.\n");
            vider_buffer_crash();
            essais++;
            continue;
        }
        vider_buffer_crash();

        printf("ID de l'accident (collision_id) : ");
        if (scanf("%ld", &id_collision) != 1) {
            printf("ID invalide.\n");
            vider_buffer_crash();
            essais++;
            continue;
        }
        vider_buffer_crash();

        essais = 0;
        cle = construire_cle_accident(annee, id_collision);
        trouve = rechercher_accident(arbre->racine, cle);
        afficher_accident(trouve);
    }
}
