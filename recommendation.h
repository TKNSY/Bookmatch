#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include <stddef.h>  
#include "catalogue.h"
typedef struct Preferences {
    const char *genre;
    const char *theme;
} Preferences;

#define POINTS_GENRE 5
#define POINTS_THEME 3
int recommendation_score(const Livre *livre, const Preferences *preferences);
size_t recommendation_filter(const Catalogue *catalogue,
                             const Preferences *preferences,
                             const Livre **resultats,
                             size_t result_capacity);

#endif
