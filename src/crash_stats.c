#include <stdio.h>
#include "crash_data.h"

NoeudAccident *rechercher_accident(NoeudAccident *racine, long long cle) {
    NoeudAccident *courant;
    int garde;

    courant = racine;
    garde = 0;

    while (courant != NULL && garde < 2000000) {
        if (cle == courant->cle) {
            return courant;
        }
        if (cle < courant->cle) {
            courant = courant->gauche;
        } else {
            courant = courant->droite;
        }
        garde++;
    }

    return NULL;
}

StatsAccident calculer_stats_accident(NoeudAccident *acc) {
    StatsAccident st;
    VehiculeCrash *veh;
    VictimeCrash *vic;
    int garde_veh;
    int garde_vic;

    st.nb_vehicules = 0;
    st.nb_victimes = 0;
    st.nb_tues = 0;
    st.nb_blesses_graves = 0;
    st.nb_blesses_legers = 0;
    st.nb_indemnes = 0;

    if (acc == NULL) {
        return st;
    }

    veh = acc->vehicules;
    garde_veh = 0;
    while (veh != NULL && garde_veh < 100000) {
        st.nb_vehicules++;

        vic = veh->victimes;
        garde_vic = 0;
        while (vic != NULL && garde_vic < 100000) {
            st.nb_victimes++;
            if (vic->gravite == 2) {
                st.nb_tues++;
            } else if (vic->gravite == 3) {
                st.nb_blesses_graves++;
            } else if (vic->gravite == 4) {
                st.nb_blesses_legers++;
            } else if (vic->gravite == 1) {
                st.nb_indemnes++;
            }
            vic = vic->suivant;
            garde_vic++;
        }

        veh = veh->suivant;
        garde_veh++;
    }

    return st;
}
