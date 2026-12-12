#include <stdio.h>
#include "crash_data.h"

int hauteur_arbre(pArbre a){
    if(a == NULL){
        return 0;
    }
    int hg = hauteur_arbre(a->fg);
    int hd = hauteur_arbre(a->fd);
    if(hg > hd){
        return 1 + hg;
    }
    return 1 + hd;
}

int compter_noeuds(pArbre a){
    if(a == NULL){
        return 0;
    }
    return 1 + compter_noeuds(a->fg) + compter_noeuds(a->fd);
}
