#include <stdlib.h>
#include <stdio.h>
#include <string.h>                                                     
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

// Vide le buffer d'entrée jusqu'au retour à la ligne ou à la fin de flux
void vider_buffer(void) {                                                 
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Point d'entrée qui vérifie les arguments et lance le mode choisi (YEAR_DATA, AGE_DATA ou CRASH_DATA)
int main(int argc, char *argv[]){
  if (argc != 3){                                                          
      printf("Usage : ./crashTech MODE nomdufichier.csv\n");
      printf("MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
      return 1;
  }
if(strcmp(argv[1], "YEAR_DATA") == 0 ) {                                   //on verifie que l'argument du nom de la fonction est bien identique a celui iniatlliser 
    TabAnnees tab;
    int i;                                                                 
    init_tab(&tab);
    if (lire_fichier_year(argv[2], &tab) != 0) {
            printf("erreur lors du chargement du fichier\n");
            return 1;
        }
       lancer_menu_year(&tab);
    for (i = 0; i < NB_ANNEES; i++) {
        liberer_arbre(tab.annees[i].ids_vus);
    }
} else if (strcmp(argv[1], "AGE_DATA") == 0) {
        ChainonAge *liste = NULL;
        if (charger_liste_ages(&liste, argv[2]) < 0) {
            printf("Erreur : impossible de lire le fichier '%s'.\n", argv[2]);
            return 1;
        }
        lancer_menu_age(liste);
        liberer_liste_ages(liste);
    }else if(strcmp(argv[1], "CRASH_DATA") == 0){
        pArbre racine = charger_crash(argv[2]);
        if(racine == NULL){
            printf("Erreur lors du chargement du fichier\n");
            return 1;
        }
        lancer_menu_crash(racine);
        liberer_arbre(racine);

    }else {
        printf("Mode inconnu : '%s'\n", argv[1]);
        printf("MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
        return 1;
    }
return 0;
}  
