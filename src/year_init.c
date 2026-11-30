#define TAILLE_LIGNE 300
#define ENTETE "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose"

int commence_par(char *ligne, char *debut)
{
    int i = 0;

    while (debut[i] != '\0' && ligne[i] == debut[i]) {
        i++;
    }
    if (debut[i] == '\0') {
        return 1;
    }
    return 0;
}

int champ_numero(char *ligne, int numero)
{
    int i = 0;
    int compteur = 0;
    int nb_chiffres = 0;
    int resultat = 0;

    while (compteur < numero && ligne[i] != '\0') {
        if (ligne[i] == ';') {
            compteur++;
        }
        i++;
    }
    if (compteur < numero) {
        return -1;
    }
    while (ligne[i] >= '0' && ligne[i] <= '9' && nb_chiffres < 9) {
        resultat = resultat * 10 + (ligne[i] - '0');
        nb_chiffres++;
        i++;
    }
    if (nb_chiffres == 0) {
        return -1;
    }
    if (ligne[i] != ';' && ligne[i] != '\0' && ligne[i] != '\n' && ligne[i] != '\r') {
        return -1;
    }
    return resultat;
}

int lire_fichier_year(char *chemin, TabAnnees *tab)
{
    FILE *fichier;
    char ligne[TAILLE_LIGNE];
    DonneeLigne donnee;
    int numero = 1;
    int taille;
    int annee;
    int id;
    int erreur = 0;

    if (chemin == NULL || tab == NULL) {
        printf("Erreur : parametre invalide.\n");
        return -1;
    }
    fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", chemin);
        return -1;
    }
    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : le fichier est vide.\n");
        erreur = 1;
    } else if (commence_par(ligne, ENTETE) == 0) {
        printf("Erreur : la premiere ligne du fichier est incorrecte.\n");
        erreur = 1;
    }
    while (erreur == 0 && fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        numero++;
        if (ligne[0] != '\n' && ligne[0] != '\r') {
            taille = 0;
            while (ligne[taille] != '\0') {
                taille++;
            }
            if (taille == TAILLE_LIGNE - 1 && ligne[taille - 1] != '\n') {
                printf("Erreur (ligne %d) : ligne trop longue.\n", numero);
                erreur = 1;
            } else {
                annee = champ_numero(ligne, 0);
                id = champ_numero(ligne, 1);
                if (annee < ANNEE_DEBUT || annee > ANNEE_FIN) {
                    printf("Erreur (ligne %d) : annee invalide.\n", numero);
                    erreur = 1;
                } else if (id < 0) {
                    printf("Erreur (ligne %d) : collision_id invalide.\n", numero);
                    erreur = 1;
                } else {
                    donnee.annee = annee;
                    donnee.id_collision = id;
                    donnee.gravite = champ_numero(ligne, 5);
                    ajout_ligne(tab, &donnee);
                }
            }
        }
    }
    fclose(fichier);
    if (erreur == 1) {
        return -1;
    }
    return 0;
}
