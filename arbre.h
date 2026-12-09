#ifndef ARBRE_H
#define ARBRE_H

#include "catalogue.h"

typedef struct NoeudArbre {
    const Livre *livre;              
    struct NoeudArbre *gauche;     
    struct NoeudArbre *droite; 
} NoeudArbre;

typedef struct Arbre {
    NoeudArbre *racine;
    int nb_comparaisons;
} Arbre;

void arbre_initialiser(Arbre *arbre);

int arbre_inserer(Arbre *arbre, const Livre *livre);

int arbre_depuis_catalogue(Arbre *arbre, const Catalogue *catalogue);

const Livre *arbre_rechercher_titre(Arbre *arbre, const char *titre);

int arbre_parcours_infixe(const Arbre *arbre, const Livre **tableau, int capacite);

void arbre_liberer(Arbre *arbre);
#endif
