#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "catalogue.h"

// si le texte renvoie notre fragement de recherche sans tenir compte de la casse alors renvoie 1
static int contient_sans_casse(const char *texte, const char *fragment)
{
    size_t longueur_fragment;
    const char *depart;

    if (texte == NULL || fragment == NULL) {
        return 0;
    }

    longueur_fragment = strlen(fragment);
    if (longueur_fragment == 0) {
        return 1;               /* une recherche vide correspond a tout */
    }
    for (depart = texte; *depart != '\0'; ++depart) {
        size_t i = 0;

        while (i < longueur_fragment && depart[i] != '\0' &&
               tolower((unsigned char)depart[i]) ==
               tolower((unsigned char)fragment[i])) {
            ++i;
        }

        if (i == longueur_fragment) {
            return 1;
        }
    }

    return 0;
}

static int assurer_capacite(Catalogue *cat)
{
    Livre *agrandi;
    int nouvelle_capacite;

    if (cat->nb_livres < cat->capacite) {
        return 1;              // place suffisante
    }
    nouvelle_capacite = (cat->capacite > 0) ? cat->capacite * 2 : CAPACITE_INITIALE;

    agrandi = (Livre *)realloc(cat->livres, (size_t)nouvelle_capacite * sizeof(Livre));
    if (agrandi == NULL) {
        return 0;           
    }

    cat->livres = agrandi;
    cat->capacite = nouvelle_capacite;
    return 1;
}

int charger_catalogue(const char *nom_fichier, Catalogue *cat)
{
    FILE *fichier;
    char ligne[512];
    int premiere_ligne = 1;

    if (cat == NULL || nom_fichier == NULL) {
        return 0;
    }

    //Catalogue vide au depart, avec une petite capacite initiale.
    cat->nb_livres = 0;
    cat->capacite = CAPACITE_INITIALE;
    cat->livres = (Livre *)malloc((size_t)cat->capacite * sizeof(Livre));
    if (cat->livres == NULL) {
        fprintf(stderr, "Erreur : allocation memoire echouee.\n");
        cat->capacite = 0;
        return 0;
    }

    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", nom_fichier);
        liberer_catalogue(cat);
        return 0;
    }

    //Lecture ligne par ligne.
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        Livre temp;
        if (premiere_ligne) {
            premiere_ligne = 0;
            continue;
        }

        //On decoupe la ligne CSV. sscanf renvoie le nombre de champs lu
        if (sscanf(ligne, "%99[^;];%99[^;];%49[^;];%49[^;];%f",
                   temp.titre, temp.auteur, temp.genre, temp.theme,
                   &temp.note) == 5) {

            if (!assurer_capacite(cat)) {
                fprintf(stderr, "Erreur : memoire insuffisante pendant le chargement.\n");
                fclose(fichier);
                liberer_catalogue(cat);
                return 0;
            }

            cat->livres[cat->nb_livres] = temp; 
            cat->nb_livres++;
        }
    }

    fclose(fichier);
    return 1;
}

void afficher_livre(const Livre *l)
{
    if (l != NULL) {
        printf("- %s (%s) | Genre: %s | Theme: %s | Note: %.1f/5\n",
               l->titre, l->auteur, l->genre, l->theme, l->note);
    }
}

void afficher_catalogue(const Catalogue *cat)
{
    int i;

    if (cat == NULL) {
        return;
    }

    printf("\n=== CATALOGUE COMPLET (%d livres) ===\n", cat->nb_livres);
    for (i = 0; i < cat->nb_livres; ++i) {
        afficher_livre(&cat->livres[i]);
    }
}

int catalogue_rechercher(const Catalogue *cat, const char *texte,
                         const Livre **resultats, int capacite_max)
{
    int i;
    int trouves = 0;

    if (cat == NULL || texte == NULL || resultats == NULL || capacite_max <= 0) {
        return 0;
    }

    for (i = 0; i < cat->nb_livres && trouves < capacite_max; ++i) {
        const Livre *livre = &cat->livres[i];

        if (contient_sans_casse(livre->titre, texte) ||
            contient_sans_casse(livre->auteur, texte)) {
            resultats[trouves] = livre;
            trouves++;
        }
    }

    return trouves;
}

int catalogue_genres_distincts(const Catalogue *cat,
                               char genres[][TAILLE_CATEGORIE], int max_genres)
{
    int i, j;
    int nb_genres = 0;

    if (cat == NULL || genres == NULL || max_genres <= 0) {
        return 0;
    }

    for (i = 0; i < cat->nb_livres && nb_genres < max_genres; ++i) {
        int deja_present = 0; // permet de controler les genres déjas ajoutés
        for (j = 0; j < nb_genres; ++j) {
            if (strcmp(genres[j], cat->livres[i].genre) == 0) {
                deja_present = 1;
                break;
            }
        }

        if (!deja_present) {
            strcpy(genres[nb_genres], cat->livres[i].genre);
            nb_genres++;
        }
    }

    return nb_genres;
}

void liberer_catalogue(Catalogue *cat)
{
    if (cat == NULL) {
        return;
    }

    if (cat->livres != NULL) {
        free(cat->livres);
        cat->livres = NULL;
    }
    cat->nb_livres = 0;
    cat->capacite = 0;
}
