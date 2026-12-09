#include <stdlib.h>
#include <ctype.h>

#include "arbre.h"

//compare deux titres sans tenir compte de la casse.              
//Retourne < 0, 0 ou > 0 (comme strcmp).                            

static int comparer_titres(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) {
            return ca - cb;
        }
        ++a;
        ++b;
    }
    //Si l'une est finie avant l'autre, la plus courte est "plus petite".
    return (unsigned char)tolower((unsigned char)*a) -
           (unsigned char)tolower((unsigned char)*b);
}

void arbre_initialiser(Arbre *arbre)
{
    if (arbre != NULL) {
        arbre->racine = NULL;
        arbre->nb_comparaisons = 0;
    }
}

static NoeudArbre *inserer_rec(NoeudArbre *racine, const Livre *livre, int *ok)
{
    if (racine == NULL) {
        NoeudArbre *noeud = (NoeudArbre *)malloc(sizeof(NoeudArbre));
        if (noeud == NULL) {
            *ok = 0;
            return NULL;
        }
        noeud->livre = livre;
        noeud->gauche = NULL;
        noeud->droite = NULL;
        return noeud;
    }

    if (comparer_titres(livre->titre, racine->livre->titre) < 0) {
        racine->gauche = inserer_rec(racine->gauche, livre, ok);
    } else {
        racine->droite = inserer_rec(racine->droite, livre, ok);
    }
    return racine;
}

int arbre_inserer(Arbre *arbre, const Livre *livre)
{
    int ok = 1;

    if (arbre == NULL || livre == NULL) {
        return 0;
    }
    arbre->racine = inserer_rec(arbre->racine, livre, &ok);
    return ok;
}

int arbre_depuis_catalogue(Arbre *arbre, const Catalogue *catalogue)
{
    int i;

    if (arbre == NULL || catalogue == NULL) {
        return 0;
    }

    arbre_initialiser(arbre);
    for (i = 0; i < catalogue->nb_livres; ++i) {
        if (!arbre_inserer(arbre, &catalogue->livres[i])) {
            arbre_liberer(arbre);        /* echec d'allocation : on nettoie */
            return 0;
        }
    }
    return 1;
}

const Livre *arbre_rechercher_titre(Arbre *arbre, const char *titre)
{
    NoeudArbre *noeud;

    if (arbre == NULL || titre == NULL) {
        return NULL;
    }

    noeud = arbre->racine;
    while (noeud != NULL) {
        int c = comparer_titres(titre, noeud->livre->titre);
        arbre->nb_comparaisons++;        /* une comparaison de plus */

        if (c == 0) {
            return noeud->livre;         /* trouve */
        }
        noeud = (c < 0) ? noeud->gauche : noeud->droite;
    }
    return NULL;                          /* pas trouve */
}

static void infixe_rec(const NoeudArbre *noeud, const Livre **tableau,
                       int capacite, int *indice)
{
    if (noeud == NULL || *indice >= capacite) {
        return;
    }
    infixe_rec(noeud->gauche, tableau, capacite, indice);
    if (*indice < capacite) {
        tableau[*indice] = noeud->livre;
        (*indice)++;
    }
    infixe_rec(noeud->droite, tableau, capacite, indice);
}

int arbre_parcours_infixe(const Arbre *arbre, const Livre **tableau, int capacite)
{
    int indice = 0;

    if (arbre == NULL || tableau == NULL || capacite <= 0) {
        return 0;
    }
    infixe_rec(arbre->racine, tableau, capacite, &indice);
    return indice;
}

static void liberer_rec(NoeudArbre *noeud)
{
    if (noeud == NULL) {
        return;
    }
    liberer_rec(noeud->gauche);
    liberer_rec(noeud->droite);
    free(noeud);
}

void arbre_liberer(Arbre *arbre)
{
    if (arbre != NULL) {
        liberer_rec(arbre->racine);
        arbre->racine = NULL;
        arbre->nb_comparaisons = 0;
    }
}
