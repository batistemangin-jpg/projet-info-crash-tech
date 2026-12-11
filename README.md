# Projet CRASH TECH - Analyse des Accidents de la Route en France (2005–2024)

CRASH TECH est une application console développée en langage C permettant d'exploiter, filtrer et analyser les données réelles d'accidents de la route survenus en France entre 2005 et 2024 à partir de fichiers .csv (données issues de l'Observatoire National de la Sécurité Routière).

L'application propose trois modes d'analyse distincts lancés en ligne de commande, chacun reposant sur une structure de données adaptée : tableau pour les statistiques annuelles, liste chaînée pour les statistiques par âge, et arbre AVL avec listes chaînées imbriquées pour la consultation détaillée d'un accident.

## Fonctionnalités

### Mode YEAR_DATA (Tableau)

* Analyse par année : Consultation des statistiques d'accidents pour chaque année comprise entre 2005 et 2024.

* Détails des gravités : Affichage du nombre total d'accidents et de la répartition par gravité (indemnes, tués, blessés graves, blessés légers).

* Menu interactif : Possibilité de consulter plusieurs années à la suite avant de quitter proprement l'application.

### Mode AGE_DATA (Liste chaînée)

* Analyse démographique : Répartition des personnes impliquées selon leur âge au moment de l'accident.

* Critères d'observation : Consultation des statistiques selon le type d'usager (conducteur, passager, piéton) et le genre.

* Filtres et visualisation : Affichage sous forme de pourcentages / pyramide avec possibilité de filtrer selon un type d'usager ou un genre précis.

### Mode CRASH_DATA (Arbre AVL + Listes chaînées)

* Recherche rapide : Indexation des accidents dans un arbre AVL trié par clé combinant l'année et l'identifiant de collision (year + collision_id, par exemple 200500000001).

* Récapitulatif complet : Affichage de la liste des véhicules impliqués (vehicle_id et type de trajet purpose) ainsi que, pour chaque véhicule, la liste des victimes associées (type d'usager, genre, âge et gravité).

* Gestion des absences : Indication claire lorsqu'aucun accident ne correspond à l'année et à l'identifiant recherchés.

### Structure du Projet

Le projet est découpé de manière modulaire afin de séparer les structures de données, le traitement statistique, l'interface utilisateur et le point d'entrée :

* include/year_data.h, src/year_data.c, src/year_stats.c, src/year_ui.c : Structures, chargement, calculs et menu du mode YEAR_DATA.

* include/age_data.h, src/age_data.c, src/age_stats.c, src/age_ui.c : Structures, liste chaînée, statistiques et menu du mode AGE_DATA.

* include/crash_data.h, src/crash_data.c, src/crash_stats.c, src/crash_ui.c : Arbre AVL, listes chaînées véhicules/victimes, recherche/statistiques et affichage du mode CRASH_DATA.

* src/main.c : Point d'entrée de l'application, contrôle des arguments en ligne de commande et aiguillage vers le mode sélectionné.

* MakeFile : Fichier de configuration automatisant la compilation et le nettoyage des fichiers générés.

### Compilation et Exécution sous Linux

Ouvrez un terminal dans le dossier racine du projet et utilisez les commandes suivantes :

## Étape 1 : Compiler avec le Makefile

make -f MakeFile


Étape 2 : Lancer l'application

Le programme requiert obligatoirement deux arguments : le mode souhaité et le chemin vers le fichier .csv :

./crashTech MODE fichier.csv


Exemples concrets par mode et utilisation des menus

Mode YEAR_DATA :

./crashTech YEAR_DATA data.csv


Une fois le chargement terminé, un menu interactif s'affiche : vous choisissez l'année souhaitée (entre 2005 et 2024) pour consulter le nombre total d'accidents et le détail des gravités, puis vous pouvez consulter d'autres années ou saisir l'option de sortie pour quitter.

Mode AGE_DATA :

./crashTech AGE_DATA data.csv


Le menu interactif vous permet de choisir si vous souhaitez visualiser les statistiques par type d'usager (conducteur, passager, piéton) ou par genre, d'appliquer des filtres (par exemple n'afficher qu'un type de victime ou un seul genre) et d'observer la répartition en pourcentages selon l'âge.

Mode CRASH_DATA :

./crashTech CRASH_DATA data.csv


Depuis le menu interactif, choisissez la recherche d'un accident puis renseignez l'année (ex. 2005) et l'identifiant de collision (collision_id, ex. 1) : le programme affiche alors le récapitulatif des véhicules impliqués (identifiant et type de trajet purpose) et, pour chacun d'eux, la liste détaillée des victimes (type d'usager, genre, âge et gravité), ou signale qu'aucun accident ne correspond.

🛠️ Compilation et Exécution sous Windows

Si vous travaillez sous Windows avec MinGW / un compilateur C :

Ouvrez une invite de commandes (cmd ou PowerShell) dans le dossier du projet.

Compilez avec le Makefile (ou directement avec gcc) :

mingw32-make -f MakeFile


Lancez l'exécutable généré en précisant le mode et le fichier CSV :

crashTech.exe YEAR_DATA data.csv


🧹 Commandes de Nettoyage utiles

Le MakeFile intègre une règle de nettoyage pour supprimer l'exécutable et les fichiers générés lors de la compilation :

Sous Linux :

make -f MakeFile clean


Sous Windows :

mingw32-make -f MakeFile clean


Pour recompiler à neuf après un nettoyage :

make -f MakeFile clean && make -f MakeFile


💾 Format des fichiers de données (.csv)

Les fichiers d'entrée attendus sont des fichiers .csv dont les colonnes sont séparées par des points-virgules (;) et respectent l'ordre suivant :
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose

Chaque ligne correspond à une victime associée à un accident et à un véhicule.

Assurez-vous que le chemin passé en argument pointe bien vers un fichier .csv accessible en lecture (qu'il soit à la racine du projet ou dans un sous-dossier comme data/).
