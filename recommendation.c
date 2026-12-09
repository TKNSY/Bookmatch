#include <ctype.h>
#include <string.h>

#include "recommendation.h"

/* Un critere estabsent s'il vaut NULL, la chaine vide ou *.*/
/* Dans ce cas l'utilisateur n'a pas exprime de préference dessus.*/
static int critere_absent(const char *texte)
{
    return texte == NULL || texte[0] == '\0' || strcmp(texte, "*") == 0;
}

static int egal_sans_casse(const char *a, const char *b)
{
    if (a == NULL || b == NULL) {
        return 0;
    }

    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}

//'texte' contient-il 'fragment' (sans tenir compte de la casse) ? 
// Sert pour le theme : "magie" doit correspondre a "Magie".
static int contient_sans_casse(const char *texte, const char *fragment)
{
    size_t longueur_fragment;
    const char *debut;

    if (texte == NULL || fragment == NULL) {
        return 0;
    }

    longueur_fragment = strlen(fragment);
    if (longueur_fragment == 0) {
        return 1;
    }

    for (debut = texte; *debut != '\0'; ++debut) {
        size_t i = 0;

        while (i < longueur_fragment && debut[i] != '\0' &&
               tolower((unsigned char)debut[i]) ==
               tolower((unsigned char)fragment[i])) {
            ++i;
        }

        if (i == longueur_fragment) {
            return 1;
        }
    }

    return 0;
}

int recommendation_score(const Livre *livre, const Preferences *preferences)
{
    int score = 0;

    if (livre == NULL || preferences == NULL) {
        return 0;
    }

    //+5 si le genre correspond exactement.
    if (!critere_absent(preferences->genre) &&
        egal_sans_casse(livre->genre, preferences->genre)) {
        score += POINTS_GENRE;
    }

    // +3 si le theme recherche est contenu dans le theme du livre.
    if (!critere_absent(preferences->theme) &&
        contient_sans_casse(livre->theme, preferences->theme)) {
        score += POINTS_THEME;
    }

    return score;
}

static int livre_est_mieux(const Livre *a, int score_a,
                           const Livre *b, int score_b)
{
    if (score_a != score_b) {
        return score_a > score_b;
    }
    return a->note > b->note;
}

size_t recommendation_filter(const Catalogue *catalogue,
                             const Preferences *preferences,
                             const Livre **resultats,
                             size_t result_capacity)
{
    size_t nombre_resultats = 0;
    size_t i;
    int criteres_fournis;

    if (catalogue == NULL || preferences == NULL || resultats == NULL ||
        result_capacity == 0 || catalogue->livres == NULL ||
        catalogue->nb_livres <= 0) {
        return 0;
    }
    criteres_fournis = !critere_absent(preferences->genre) ||
                       !critere_absent(preferences->theme);
    for (i = 0; i < (size_t)catalogue->nb_livres; ++i) {
        const Livre *candidat = &catalogue->livres[i];
        int score = recommendation_score(candidat, preferences);
        size_t position = 0;
        size_t j;

        //Si des criteres existent, on ecarte les livres sans correspondance.
        if (criteres_fournis && score == 0) {
            continue;
        }

        //On cherche la position d'insertion dans le tableau deja trie : on s'arrete des que le candidat est meilleur que le resultat situe a 'position'.
        while (position < nombre_resultats) {
            int score_existant = recommendation_score(resultats[position], preferences);

            if (livre_est_mieux(candidat, score, resultats[position], score_existant)) {
                break;
            }
            ++position;
        }
        if (position >= result_capacity) {
            continue;
        }
        if (nombre_resultats < result_capacity) {
            ++nombre_resultats;
        }
        for (j = nombre_resultats - 1; j > position; --j) {
            resultats[j] = resultats[j - 1];
        }
        resultats[position] = candidat;
    }

    return nombre_resultats;
}
