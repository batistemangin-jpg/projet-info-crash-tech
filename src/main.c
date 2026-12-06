#include <stdlib.h>
#include <stdio.h>
#include <string.h>                                                     
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"
void vider_buffer(void) {                                                 
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
int main(int argc, char *argv[]){
  if (argc != 3){                                                          // le code verifie qu'il y a bien 3 arguments
      printf("Usage : ./crashTech MODE nomdufichier.csv\n");
      printf("MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
      return 1;
  }
if(strcmp(argv[1], "YEAR_DATA") == 0 ) {                                   //on verifie que l'argument du nom de la fonction est bien identique a celui iniatlliser 
    TabAnnees tab;                                                         // puis on initalise le tableau
    init_tab(&tab);
    if (lire_fichier_year(argv[2], &tab) != 0) {
            return 1;
        }else {                                                            //en cas d'erreur rappel de l'usage pour appeler les arguments
    printf("erreur arguments invalide\n");
    printf("Usage : ./crashTech MODE nomdufichier.csv\n");
    printf("MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
}
    lancer_menu_year(&tab);
}
if(strcmp(argv[1], "AGE_DATA") == 0 ) {                                   //on verifie que l'argument du nom de la fonction est bien identique a celui iniatlliser 
    TabAnnees tab;                                                         // puis on initalise le tableau
    init_tab(&tab);
    if (lire_fichier_year(argv[2], &tab) != 0) {
            return 1;
        }else {                                                            //en cas d'erreur rappel de l'usage pour appeler les arguments
    printf("erreur arguments invalide\n");
    printf("Usage : ./crashTech MODE nomdufichier.csv\n");
    printf("MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
}
    lancer_menu_year(&tab);
}
return 0;
}  
