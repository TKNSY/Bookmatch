// BookMatch - ESGI 2A2 - Cherihane ADAM, Mohamed Reda BENBETKA, Thivien KANDASAMY
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "catalogue.h"
#include "recommendation.h"
#include "interface.h"
#include "arbre.h"

#define FICHIER_CATALOGUE "catalogue.csv"
static void benchmark_recherche(const Catalogue *catalogue, const char *titre_cible)
{
    Arbre arbre;
    const Livre *trouve;
    int comparaisons_lineaires = 0;
    int i;

    if (!arbre_depuis_catalogue(&arbre, catalogue)) {
        return;
    }
    trouve = arbre_rechercher_titre(&arbre, titre_cible);

    for (i = 0; i < catalogue->nb_livres; ++i) {
        comparaisons_lineaires++;
        if (strcmp(catalogue->livres[i].titre, titre_cible) == 0) {
            break;
        }
    }

    printf("\n=== BENCHMARK : recherche du titre \"%s\" ===\n", titre_cible);
    printf("Arbre binaire     : %d comparaison(s) -> %s\n",
           arbre.nb_comparaisons, (trouve != NULL) ? "trouve" : "absent");
    printf("Parcours lineaire : %d comparaison(s)\n", comparaisons_lineaires);

    arbre_liberer(&arbre);
}
static void mode_console(const Catalogue *catalogue){
    const Livre *resultats[5];
    Preferences prefs;
    size_t n, i;

    afficher_catalogue(catalogue);
    prefs.genre = "Fantasy";
    prefs.theme = "";
    n = recommendation_filter(catalogue, &prefs, resultats, 5);

    printf("\n=== EXEMPLE DE RECOMMANDATION (genre = Fantasy) ===\n");
    if (n == 0) {
        printf("Aucun resultat.\n");
    }
    for (i = 0; i < n; ++i) {
        printf("%zu. ", i + 1);
        afficher_livre(resultats[i]);
    }
    // fonction de démo
    benchmark_recherche(catalogue, "Orgueil et Prejuges");
}

int main(int argc, char **argv){
    Catalogue catalogue;
    int forcer_console = 0;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--console") == 0) {
            forcer_console = 1;
         }
    }

    printf("=== BOOKMATCH ===\n");
    if (!charger_catalogue(FICHIER_CATALOGUE, &catalogue)) {
        fprintf(stderr, "Arret : impossible de charger le catalogue.\n");
        return EXIT_FAILURE;
    }
    printf("Catalogue charge : %d livres.\n", catalogue.nb_livres);

    if (catalogue.nb_livres == 0) {
        fprintf(stderr, "Attention : le catalogue est vide.\n");
    }

    //si jamais problème sdl, un mode console a rapidement été implanté
    if (forcer_console) {
        mode_console(&catalogue);
    } else if (lancer_interface(&catalogue) != 0) {
        fprintf(stderr,
            "Interface graphique indisponible : passage en mode console.\n");
        mode_console(&catalogue);
    }
    liberer_catalogue(&catalogue);
    return EXIT_SUCCESS;
}
