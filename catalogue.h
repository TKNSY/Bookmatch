#ifndef CATALOGUE_H
#define CATALOGUE_H
/* Tailles maximales des champs texte d'un livre. */
#define TAILLE_TEXTE 100
#define TAILLE_CATEGORIE 50
/* Capacite initiale du tableau dynamique de livres. */
#define CAPACITE_INITIALE 8

typedef struct Livre {
    char titre[TAILLE_TEXTE];
    char auteur[TAILLE_TEXTE];
    char genre[TAILLE_CATEGORIE];
    char theme[TAILLE_CATEGORIE];
    float note;                 
} Livre;

typedef struct Catalogue {
    Livre *livres;
    int nb_livres;
    int capacite;
} Catalogue;

int charger_catalogue(const char *nom_fichier, Catalogue *cat);

void afficher_livre(const Livre *l);
void afficher_catalogue(const Catalogue *cat);


int catalogue_rechercher(const Catalogue *cat, const char *texte,
                         const Livre **resultats, int capacite_max);

int catalogue_genres_distincts(const Catalogue *cat,
                               char genres[][TAILLE_CATEGORIE], int max_genres);

void liberer_catalogue(Catalogue *cat);

#endif 
