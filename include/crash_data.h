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
