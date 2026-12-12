void lancer_menu_crash(pArbre racine){
    int choix;
    int retour;
    int annee, collision_id;
    long long cle;
    pArbre noeud;

    do {
        printf("\n+================================+\n");
        printf("|       MENU CRASH_DATA          |\n");
        printf("+--------------------------------+\n");
        printf("|  1. Rechercher un accident     |\n");
        printf("|  0. Quitter                    |\n");
        printf("+================================+\n");
        printf("Choix : ");
        retour = scanf("%d", &choix);
        if(retour != 1){
            printf("Saisie invalide, entrez un nombre.\n");
            vider_buffer_crash();
            choix = -1;
        } else {
            vider_buffer_crash();
            if(choix == 1){
                printf("Annee : ");
                retour = scanf("%d", &annee);
                if(retour != 1){
                    printf("Annee invalide.\n");
                    vider_buffer_crash();
                } else {
                    vider_buffer_crash();
                    printf("Collision ID : ");
                    retour = scanf("%d", &collision_id);
                    if(retour != 1){
                        printf("Collision ID invalide.\n");
                        vider_buffer_crash();
                    } else {
                        vider_buffer_crash();
                        cle = construire_cle(annee, collision_id);
                        noeud = recherche(racine, cle);
                        afficher_accident(noeud);
                    }
                }
            } else if(choix == 0){
                printf("Retour au menu principal\n");
            } else {
                printf("Choix invalide.\n");
            }
        }
    } while(choix != 0);
}
