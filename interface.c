#include <stdio.h>
#include <string.h>
#include <SDL.h>
#include <SDL_ttf.h>
#include "interface.h"
#include "recommendation.h"
#include "arbre.h"


#define LARGEUR_FENETRE 960
#define HAUTEUR_FENETRE 640
#define HAUTEUR_ENTETE   74
#define MARGE            24
#define MAX_RESULTATS    5      // on limite les resultats, genre et listes à des constantes pour garantir une app fluide
#define MAX_GENRES       16
#define MAX_LISTE        128  

typedef enum {
    ECRAN_ACCUEIL,
    ECRAN_PREFERENCES,
    ECRAN_RESULTATS,
    ECRAN_CATALOGUE,
    ECRAN_RECHERCHE
} Ecran;

typedef enum {
    CHAMP_AUCUN,
    CHAMP_THEME,
    CHAMP_RECHERCHE
} ChampActif;

typedef struct AppUI AppUI;
struct AppUI {
            SDL_Renderer *rendu;
            TTF_Font *police;         
            TTF_Font *police_gras; 
            TTF_Font *police_titre;
            const Catalogue *catalogue;

            Ecran ecran;
            char genre[TAILLE_CATEGORIE]; 
            char theme[TAILLE_TEXTE];
            const Livre *resultats[MAX_RESULTATS];
            int nb_resultats;
            char recherche[TAILLE_TEXTE];
            const Livre *rech_resultats[MAX_LISTE];
            int nb_rech;
            char genres[MAX_GENRES][TAILLE_CATEGORIE];
            int nb_genres;

            Arbre arbre;
            const Livre *ordre_alpha[MAX_LISTE];
            int nb_alpha;

            ChampActif champ_actif;
            int defilement;
            int souris_x, souris_y;
            int clic;
            int molette;
} ;


static const SDL_Color FOND        = { 244, 241, 234, 255 };
static const SDL_Color CARTE       = { 255, 255, 255, 255 };
static const SDL_Color ENCRE       = {  43,  43,  43, 255 };
static const SDL_Color GRIS        = { 120, 115, 108, 255 };
static const SDL_Color ACCENT      = { 140,  74,  47, 255 };
static const SDL_Color ACCENT_CLAIR= { 214, 196, 184, 255 };
static const SDL_Color VERT        = {  62, 107,  90, 255 };
static const SDL_Color BLANC       = { 255, 255, 255, 255 };
static const SDL_Color BORDURE     = { 222, 216, 206, 255 };

static void remplir_rect(SDL_Renderer *r, int x, int y, int w, int h, SDL_Color c){
    SDL_Rect rect = { x, y, w, h };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(r, &rect);
}

static void contour_rect(SDL_Renderer *r, int x, int y, int w, int h, SDL_Color c){
    SDL_Rect rect = { x, y, w, h };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderDrawRect(r, &rect);
}

static int dessiner_texte(AppUI *ui, TTF_Font *police, const char *texte,int x, int y, SDL_Color couleur){
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Rect dest;

    if (texte == NULL || texte[0] == '\0') {
        return 0;
    }

    surface = TTF_RenderUTF8_Blended(police, texte, couleur);
    if (surface == NULL) {
        return 0;
    }

    texture = SDL_CreateTextureFromSurface(ui->rendu, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return 0;
    }

    dest.x = x;
    dest.y = y;
    dest.w = surface->w;
    dest.h = surface->h;
    SDL_RenderCopy(ui->rendu, texture, NULL, &dest);

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
    return dest.w;
}
static void dessiner_texte_centre(AppUI *ui, TTF_Font *police, const char *texte, int x, int largeur, int y, SDL_Color couleur){
    int w = 0, h = 0;
    if (texte == NULL || texte[0] == '\0') {
        return;
    }
    TTF_SizeUTF8(police, texte, &w, &h);
    dessiner_texte(ui, police, texte, x + (largeur - w) / 2, y, couleur);
}

static int souris_dans(const AppUI *ui, int x, int y, int w, int h){
    return ui->souris_x >= x && ui->souris_x < x + w &&
           ui->souris_y >= y && ui->souris_y < y + h;
}

static int bouton(AppUI *ui, int x, int y, int w, int h, const char *libelle, int plein){
    int survol = souris_dans(ui, x, y, w, h);
    SDL_Color fond;
    SDL_Color texte_couleur;
    if (plein) {
        fond = survol ? VERT : ACCENT;
        texte_couleur = BLANC;
    } else {
        fond = survol ? ACCENT_CLAIR : CARTE;
        texte_couleur = ENCRE;
    }
    remplir_rect(ui->rendu, x, y, w, h, fond);
    contour_rect(ui->rendu, x, y, w, h, BORDURE);
    dessiner_texte_centre(ui, ui->police_gras, libelle, x, w,
                          y + (h - 22) / 2, texte_couleur);

    return survol && ui->clic;
}

static TTF_Font *charger_police(int taille, int gras){
    int i;
    const char *chemins_normaux[] = {
        "assets/LiberationSans-Regular.ttf",
        "./assets/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    const char *chemins_gras[] = {
        "assets/LiberationSans-Bold.ttf",
        "./assets/LiberationSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf"
    };
    const char **chemins = gras ? chemins_gras : chemins_normaux;
    int nb = 5;

    for (i = 0; i < nb; ++i) {
        TTF_Font *f = TTF_OpenFont(chemins[i], taille);
        if (f != NULL) {
            return f;
        }
    }
    return NULL;
}


static void dessiner_entete(AppUI *ui){
    remplir_rect(ui->rendu, 0, 0, LARGEUR_FENETRE, HAUTEUR_ENTETE, ACCENT);
    dessiner_texte(ui, ui->police_titre, "BookMatch", MARGE, 16, BLANC);
    dessiner_texte(ui, ui->police, "Recommandation de livres", MARGE + 220, 28, ACCENT_CLAIR);

    if (ui->ecran != ECRAN_ACCUEIL) {
        if (bouton(ui, LARGEUR_FENETRE - 150 - MARGE, 18, 150, 38, "Accueil", 0)) {
            ui->ecran = ECRAN_ACCUEIL;
            ui->champ_actif = CHAMP_AUCUN;
            ui->defilement = 0;
        }
    }
}

static void ecran_accueil(AppUI *ui){
    int cx = LARGEUR_FENETRE / 2;
    int largeur_b = 420;
    int x = cx - largeur_b / 2;
    int y = 180;

    dessiner_texte_centre(ui, ui->police_titre, "Bienvenue sur BookMatch",
                          0, LARGEUR_FENETRE, 120, ENCRE);
    dessiner_texte_centre(ui, ui->police,
                          "Trouvez des livres faits pour vos gouts.",
                          0, LARGEUR_FENETRE, 160, GRIS);

    if (bouton(ui, x, y, largeur_b, 52, "Trouver des recommandations", 1)) {
        ui->ecran = ECRAN_PREFERENCES;
        ui->champ_actif = CHAMP_AUCUN;
    }
    if (bouton(ui, x, y + 70, largeur_b, 52, "Parcourir le catalogue", 0)) {
        ui->ecran = ECRAN_CATALOGUE;
        ui->defilement = 0;
    }
    if (bouton(ui, x, y + 140, largeur_b, 52, "Rechercher un livre", 0)) {
        ui->ecran = ECRAN_RECHERCHE;
        ui->champ_actif = CHAMP_RECHERCHE;
        ui->defilement = 0;
    }
    if (bouton(ui, x, y + 210, largeur_b, 52, "Quitter", 0)) {
        SDL_Event q;
        q.type = SDL_QUIT;
        SDL_PushEvent(&q);
    }

    dessiner_texte_centre(ui, ui->police,
        "Catalogue local - aucune connexion Internet requise.",
        0, LARGEUR_FENETRE, HAUTEUR_FENETRE - 48, GRIS);
}

static void calculer_recommandations(AppUI *ui){
    Preferences prefs;
    prefs.genre = (ui->genre[0] != '\0') ? ui->genre : "*";
    prefs.theme = ui->theme;        /* peut etre "" */

    ui->nb_resultats = (int)recommendation_filter(ui->catalogue, &prefs,
                                                  ui->resultats, MAX_RESULTATS);
    ui->ecran = ECRAN_RESULTATS;
    ui->defilement = 0;
}

static void ecran_preferences(AppUI *ui){
    int x = MARGE;
    int y = HAUTEUR_ENTETE + MARGE;
    int i;
    int bx, by, bw = 210, bh = 40;
    int colonnes = 4;
    SDL_Rect champ;

    dessiner_texte(ui, ui->police_gras, "1. Choisissez un genre", x, y, ENCRE);
    y += 34;
    for (i = 0; i <= ui->nb_genres; ++i) {
        const char *libelle = (i == 0) ? "Peu importe" : ui->genres[i - 1];
        int col = i % colonnes;
        int lig = i / colonnes;
        int selectionne;

        bx = x + col * (bw + 12);
        by = y + lig * (bh + 12);
        if (i == 0) {
            selectionne = (ui->genre[0] == '\0');
        } else {
            selectionne = (strcmp(ui->genre, ui->genres[i - 1]) == 0);
        }

        if (selectionne) {
            remplir_rect(ui->rendu, bx, by, bw, bh, VERT);
            contour_rect(ui->rendu, bx, by, bw, bh, BORDURE);
            dessiner_texte_centre(ui, ui->police_gras, libelle, bx, bw, by + 9, BLANC);
            if (souris_dans(ui, bx, by, bw, bh) && ui->clic && i == 0) {
                ui->genre[0] = '\0';
            }
        } else {
            if (bouton(ui, bx, by, bw, bh, libelle, 0)) {
                if (i == 0) {
                    ui->genre[0] = '\0';
                } else {
                    strcpy(ui->genre, ui->genres[i - 1]);
                }
            }
        }
    }

    y += ((ui->nb_genres / colonnes) + 1) * (bh + 12) + 20;

    dessiner_texte(ui, ui->police_gras, "2. Theme recherche (facultatif)", x, y, ENCRE);
    y += 34;

    champ.x = x;
    champ.y = y;
    champ.w = 520;
    champ.h = 44;
    remplir_rect(ui->rendu, champ.x, champ.y, champ.w, champ.h, CARTE);
    contour_rect(ui->rendu, champ.x, champ.y, champ.w, champ.h,
                 (ui->champ_actif == CHAMP_THEME) ? ACCENT : BORDURE);

    if (ui->theme[0] != '\0') {
        dessiner_texte(ui, ui->police, ui->theme, champ.x + 12, champ.y + 10, ENCRE);
    } else {
        dessiner_texte(ui, ui->police, "ex: magie, dystopie, enquete...",
                       champ.x + 12, champ.y + 10, GRIS);
    }
    if (souris_dans(ui, champ.x, champ.y, champ.w, champ.h) && ui->clic) {
        ui->champ_actif = CHAMP_THEME;
    }

    y += 70;
    dessiner_texte(ui, ui->police,
        "Score : +5 si le genre correspond, +3 si le theme correspond.",
        x, y, GRIS);
    if (bouton(ui, x, HAUTEUR_FENETRE - 70, 300, 50, "Voir les recommandations", 1)) {
        calculer_recommandations(ui);
    }
}

static void carte_livre(AppUI *ui, const Livre *livre, int x, int y, int w,int rang, int score){
    char ligne[256];

    remplir_rect(ui->rendu, x, y, w, 72, CARTE);
    contour_rect(ui->rendu, x, y, w, 72, BORDURE);

    if (rang > 0) {
        char num[8];
        snprintf(num, sizeof(num), "%d", rang);
        remplir_rect(ui->rendu, x, y, 46, 72, ACCENT);
        dessiner_texte_centre(ui, ui->police_titre, num, x, 46, y + 20, BLANC);
    }

    dessiner_texte(ui, ui->police_gras, livre->titre, x + 60, y + 10, ENCRE);
    snprintf(ligne, sizeof(ligne), "%s", livre->auteur);
    dessiner_texte(ui, ui->police, ligne, x + 60, y + 34, GRIS);

    snprintf(ligne, sizeof(ligne), "%s - %s", livre->genre, livre->theme);
    dessiner_texte(ui, ui->police, ligne, x + 300, y + 34, VERT);

    snprintf(ligne, sizeof(ligne), "Note %.1f/5", livre->note);
    dessiner_texte(ui, ui->police, ligne, x + w - 200, y + 10, ENCRE);

    if (score >= 0) {
        snprintf(ligne, sizeof(ligne), "Score %d", score);
        dessiner_texte(ui, ui->police_gras, ligne, x + w - 200, y + 34, ACCENT);
    }
}

static void ecran_resultats(AppUI *ui){
    int x = MARGE;
    int y = HAUTEUR_ENTETE + MARGE;
    int w = LARGEUR_FENETRE - 2 * MARGE;
    int i;
    char titre[128];
    Preferences prefs;

    prefs.genre = (ui->genre[0] != '\0') ? ui->genre : "*";
    prefs.theme = ui->theme;

    if (ui->genre[0] != '\0' && ui->theme[0] != '\0') {
        snprintf(titre, sizeof(titre), "Recommandations pour %s / %s",ui->genre, ui->theme);
    } else if (ui->genre[0] != '\0') {
        snprintf(titre, sizeof(titre), "Recommandations pour le genre %s", ui->genre);
    } else if (ui->theme[0] != '\0') {
        snprintf(titre, sizeof(titre), "Recommandations pour le theme %s", ui->theme);
    } else {
        snprintf(titre, sizeof(titre), "Les livres les mieux notes");
    }
    dessiner_texte(ui, ui->police_gras, titre, x, y, ENCRE);
    y += 40;

    if (ui->nb_resultats == 0) {
        remplir_rect(ui->rendu, x, y, w, 72, CARTE);
        contour_rect(ui->rendu, x, y, w, 72, BORDURE);
        dessiner_texte(ui, ui->police,
            "Aucun livre ne correspond a vos criteres. Essayez un autre theme.",
            x + 20, y + 24, GRIS);
    }

    for (i = 0; i < ui->nb_resultats; ++i) {
        int score = recommendation_score(ui->resultats[i], &prefs);
        carte_livre(ui, ui->resultats[i], x, y + i * 82, w, i + 1, score);
    }

    if (bouton(ui, x, HAUTEUR_FENETRE - 64, 260, 46, "Modifier mes preferences", 0)) {
        ui->ecran = ECRAN_PREFERENCES;
    }
}


static void liste_defilante(AppUI *ui, const Livre **livres, int nb,int y_haut, int y_bas){
    int x = MARGE;
    int w = LARGEUR_FENETRE - 2 * MARGE;
    int hauteur_ligne = 64;
    int hauteur_totale = nb * hauteur_ligne;
    int zone = y_bas - y_haut;
    int i;
    SDL_Rect clip;
    ui->defilement -= ui->molette * 40;
    if (ui->defilement < 0) {
        ui->defilement = 0;
    }
    if (hauteur_totale > zone && ui->defilement > hauteur_totale - zone) {
        ui->defilement = hauteur_totale - zone;
    }
    if (hauteur_totale <= zone) {
        ui->defilement = 0;
    }
    clip.x = 0;
    clip.y = y_haut;
    clip.w = LARGEUR_FENETRE;
    clip.h = zone;
    SDL_RenderSetClipRect(ui->rendu, &clip);

    for (i = 0; i < nb; ++i) {
        int y = y_haut + i * hauteur_ligne - ui->defilement;
        char ligne[256];

        if (y + hauteur_ligne < y_haut || y > y_bas) {
            continue;   
        }
        remplir_rect(ui->rendu, x, y, w, hauteur_ligne - 8, CARTE);
        contour_rect(ui->rendu, x, y, w, hauteur_ligne - 8, BORDURE);
        dessiner_texte(ui, ui->police_gras, livres[i]->titre, x + 14, y + 8, ENCRE);
        snprintf(ligne, sizeof(ligne), "%s", livres[i]->auteur);
        dessiner_texte(ui, ui->police, ligne, x + 14, y + 32, GRIS);
        snprintf(ligne, sizeof(ligne), "%s - %s", livres[i]->genre, livres[i]->theme);
        dessiner_texte(ui, ui->police, ligne, x + 360, y + 32, VERT);
        snprintf(ligne, sizeof(ligne), "Note %.1f/5", livres[i]->note);
        dessiner_texte(ui, ui->police, ligne, x + w - 150, y + 8, ENCRE);
    }

    SDL_RenderSetClipRect(ui->rendu, NULL);
}

static void ecran_catalogue(AppUI *ui){
    int x = MARGE;
    int y = HAUTEUR_ENTETE + MARGE;
    char titre[80];
    snprintf(titre, sizeof(titre), "Catalogue - %d livres (ordre alphabetique)",ui->catalogue->nb_livres);
    dessiner_texte(ui, ui->police_gras, titre, x, y, ENCRE);
    liste_defilante(ui, ui->ordre_alpha, ui->nb_alpha, y + 40, HAUTEUR_FENETRE - MARGE);
}

static void ecran_recherche(AppUI *ui){
    int x = MARGE;
    int y = HAUTEUR_ENTETE + MARGE;
    SDL_Rect champ;
    char info[96];
    dessiner_texte(ui, ui->police_gras, "Rechercher par titre ou auteur", x, y, ENCRE);
    y += 36;
    champ.x = x;
    champ.y = y;
    champ.w = LARGEUR_FENETRE - 2 * MARGE;
    champ.h = 46;
    remplir_rect(ui->rendu, champ.x, champ.y, champ.w, champ.h, CARTE);
    contour_rect(ui->rendu, champ.x, champ.y, champ.w, champ.h,
                 (ui->champ_actif == CHAMP_RECHERCHE) ? ACCENT : BORDURE);

    if (ui->recherche[0] != '\0') {
        dessiner_texte(ui, ui->police, ui->recherche, champ.x + 12, champ.y + 11, ENCRE);
    } 
    else {
        dessiner_texte(ui, ui->police, "Tapez un titre ou un auteur...",champ.x + 12, champ.y + 11, GRIS);
    }
    if (souris_dans(ui, champ.x, champ.y, champ.w, champ.h) && ui->clic) {
        ui->champ_actif = CHAMP_RECHERCHE;
    }

    y += 58;
    if (ui->recherche[0] == '\0') {
        snprintf(info, sizeof(info), "Commencez a taper pour voir les resultats.");
    } 
    else {
        snprintf(info, sizeof(info), "%d resultat(s) trouve(s).", ui->nb_rech);
    }
    dessiner_texte(ui, ui->police, info, x, y, GRIS);

    liste_defilante(ui, ui->rech_resultats, ui->nb_rech, y + 32, HAUTEUR_FENETRE - MARGE);
}


static void ajouter_texte(AppUI *ui, const char *saisie)
{
    char *cible = NULL;
    size_t taille_max = 0;

    if (ui->champ_actif == CHAMP_THEME) {
        cible = ui->theme;
        taille_max = TAILLE_TEXTE;
    } else if (ui->champ_actif == CHAMP_RECHERCHE) {
        cible = ui->recherche;
        taille_max = TAILLE_TEXTE;
    }

    if (cible != NULL && strlen(cible) + strlen(saisie) < taille_max - 1) {
        strcat(cible, saisie);
        if (ui->champ_actif == CHAMP_RECHERCHE) {
            ui->nb_rech = catalogue_rechercher(ui->catalogue, ui->recherche,
                                               ui->rech_resultats, MAX_LISTE);
            ui->defilement = 0;
        }
    }
}

static void effacer_caractere(AppUI *ui)
{
    char *cible = NULL;
    size_t n;

    if (ui->champ_actif == CHAMP_THEME) {
        cible = ui->theme;
    } else if (ui->champ_actif == CHAMP_RECHERCHE) {
        cible = ui->recherche;
    }

    if (cible != NULL) {
        n = strlen(cible);
        if (n > 0) {
            cible[n - 1] = '\0';
            if (ui->champ_actif == CHAMP_RECHERCHE) {
                ui->nb_rech = catalogue_rechercher(ui->catalogue, ui->recherche,
                                                   ui->rech_resultats, MAX_LISTE);
                ui->defilement = 0;
            }
        }
    }
}

static void dessiner_frame(AppUI *ui)
{
    SDL_SetRenderDrawColor(ui->rendu, FOND.r, FOND.g, FOND.b, FOND.a);
    SDL_RenderClear(ui->rendu);

    dessiner_entete(ui);

    switch (ui->ecran) {
        case ECRAN_ACCUEIL:     ecran_accueil(ui);     break;
        case ECRAN_PREFERENCES: ecran_preferences(ui); break;
        case ECRAN_RESULTATS:   ecran_resultats(ui);   break;
        case ECRAN_CATALOGUE:   ecran_catalogue(ui);   break;
        case ECRAN_RECHERCHE:   ecran_recherche(ui);   break;
    }
}

static int initialiser_sdl(AppUI *ui, SDL_Window **fenetre, const Catalogue *catalogue, int cache){
    Uint32 flags = cache ? SDL_WINDOW_HIDDEN : SDL_WINDOW_SHOWN;
    memset(ui, 0, sizeof(*ui));
    ui->catalogue = catalogue;
    ui->ecran = ECRAN_ACCUEIL;
    ui->champ_actif = CHAMP_AUCUN;
    ui->souris_x = -1;
    ui->souris_y = -1;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return 1;
    }
    if (TTF_Init() != 0) {
        fprintf(stderr, "Erreur TTF_Init : %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    *fenetre = SDL_CreateWindow("BookMatch",
                                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                LARGEUR_FENETRE, HAUTEUR_FENETRE, flags);
    if (*fenetre == NULL) {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    ui->rendu = SDL_CreateRenderer(*fenetre, -1, SDL_RENDERER_ACCELERATED);
    if (ui->rendu == NULL) {
        ui->rendu = SDL_CreateRenderer(*fenetre, -1, 0);  /* repli sans acceleration */
    }
    if (ui->rendu == NULL) {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(*fenetre);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderDrawBlendMode(ui->rendu, SDL_BLENDMODE_BLEND);

    ui->police       = charger_police(18, 0);
    ui->police_gras  = charger_police(18, 1);
    ui->police_titre = charger_police(28, 1);
    if (ui->police == NULL || ui->police_gras == NULL || ui->police_titre == NULL) {
        fprintf(stderr, "Erreur : police introuvable (dossier assets/).\n");
        if (ui->police)       TTF_CloseFont(ui->police);
        if (ui->police_gras)  TTF_CloseFont(ui->police_gras);
        if (ui->police_titre) TTF_CloseFont(ui->police_titre);
        SDL_DestroyRenderer(ui->rendu);
        SDL_DestroyWindow(*fenetre);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    ui->nb_genres = catalogue_genres_distincts(catalogue, ui->genres, MAX_GENRES);
    arbre_depuis_catalogue(&ui->arbre, catalogue);
    ui->nb_alpha = arbre_parcours_infixe(&ui->arbre, ui->ordre_alpha, MAX_LISTE);
    return 0;
}

static void liberer_sdl(AppUI *ui, SDL_Window *fenetre)
{
    arbre_liberer(&ui->arbre);
    if (ui->police)       TTF_CloseFont(ui->police);
    if (ui->police_gras)  TTF_CloseFont(ui->police_gras);
    if (ui->police_titre) TTF_CloseFont(ui->police_titre);
    if (ui->rendu)        SDL_DestroyRenderer(ui->rendu);
    if (fenetre)          SDL_DestroyWindow(fenetre);
    TTF_Quit();
    SDL_Quit();
}

// boucle qui exploite nos
int lancer_interface(const Catalogue *catalogue)
{
    SDL_Window *fenetre = NULL;
    AppUI ui;
    int en_marche = 1;

    if (catalogue == NULL) {
        return 1;
    }
    if (initialiser_sdl(&ui, &fenetre, catalogue, 0) != 0) {
        return 1;
    }

    SDL_StartTextInput();

    while (en_marche) {
        SDL_Event e;

        /* Etat des evenements remis a zero pour cette frame. */
        ui.clic = 0;
        ui.molette = 0;

        while (SDL_PollEvent(&e)) {
            switch (e.type) {
                case SDL_QUIT:
                    en_marche = 0;
                    break;
                case SDL_MOUSEMOTION:
                    ui.souris_x = e.motion.x;
                    ui.souris_y = e.motion.y;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if (e.button.button == SDL_BUTTON_LEFT) {
                        ui.souris_x = e.button.x;
                        ui.souris_y = e.button.y;
                        ui.clic = 1;
                    }
                    break;
                case SDL_MOUSEWHEEL:
                    ui.molette = e.wheel.y;
                    break;
                case SDL_TEXTINPUT:
                    ajouter_texte(&ui, e.text.text);
                    break;
                case SDL_KEYDOWN:
                    if (e.key.keysym.sym == SDLK_BACKSPACE) {
                        effacer_caractere(&ui);
                    } else if (e.key.keysym.sym == SDLK_ESCAPE) {
                        if (ui.ecran == ECRAN_ACCUEIL) {
                            en_marche = 0;
                        } else {
                            ui.ecran = ECRAN_ACCUEIL;
                            ui.champ_actif = CHAMP_AUCUN;
                            ui.defilement = 0;
                        }
                    }
                    break;
                default:
                    break;
            }
        }

        /* --- Rendu de la frame --- */
        dessiner_frame(&ui);
        SDL_RenderPresent(ui.rendu);
        SDL_Delay(16);           /* ~60 images par seconde */
    }

    /* Liberation des ressources SDL. */
    SDL_StopTextInput();
    liberer_sdl(&ui, fenetre);
    return 0;
}