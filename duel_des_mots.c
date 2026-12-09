#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAILLE_TEXTE 50   
#define MAX_SCORES   100  

typedef struct element {
    char texte[TAILLE_TEXTE];
    int score;
    int difficulte;
    int nb_mots;
    struct element *suivant;
} element_t;

typedef element_t *liste_t;

element_t *creer_element(const char *texte, int score, int difficulte, int nb_mots);

int ajouter_fin(liste_t *liste, const char *texte, int score, int difficulte, int nb_mots);

int inserer_trie(liste_t *liste, const char *texte, int score, int difficulte, int nb_mots);

int rechercher_mot(liste_t liste, const char *texte);

int taille_liste(liste_t liste);

void afficher_mots_trouves(liste_t liste);

void tronquer(liste_t *liste, int n);

void free_list(liste_t liste);
element_t *retirer_dernier(liste_t *liste);

#define TAILLE_MOT        50  
#define LONGUEUR_MIN_MOT   2  
#define NB_COLONNES        6  

typedef struct node {
    char mot[50];
    struct node *fils_gauche;
    struct node *fils_droit;
} node_t;

typedef node_t *bintree_t;

node_t *new_node(const char *mot);

bintree_t insert(bintree_t arbre, const char *mot, int *ajoute);

int existe_elt(bintree_t arbre, const char *mot);

void parcours_infixe(bintree_t arbre, int *compteur);

int nb_noeuds(bintree_t arbre);

int hauteur(bintree_t arbre);

int mot_formable(const char *mot, const int dispo[26]);

int mots_formables(bintree_t arbre, const int dispo[26], liste_t *resultat);

void free_tree(bintree_t arbre);

#define MAX_LETTRES            9   
#define POINTS_PAR_LETTRE     10   
#define BONUS_TIRAGE_COMPLET  50   
#define COUT_INDICE           10   
#define TAILLE_NOM            30   

typedef enum { FACILE = 1, MOYEN = 2, DIFFICILE = 3 } difficulte_t;

typedef struct {
    char lettres[MAX_LETTRES + 1]; 
    int nb;                        
    int dispo[26];                 
} tirage_t;

typedef struct {
    char nom[TAILLE_NOM];
    int score;
    int nb_indices;   
    int a_termine;    
    liste_t trouves;  
} joueur_t;

int lire_ligne(char *buf, int taille);

int normaliser_mot(char *mot);

int nb_lettres_difficulte(int difficulte);
const char *nom_difficulte(int difficulte);

void generer_tirage(tirage_t *tirage, int difficulte, bintree_t dict);
void afficher_tirage(const tirage_t *tirage);

int calculer_points(const char *mot, const tirage_t *tirage);

int init_joueur(joueur_t *joueur, const char *nom);
void liberer_joueur(joueur_t *joueur);

void jouer_partie(bintree_t dict, int difficulte, int nb_joueurs, joueur_t joueurs[]);

#define FICHIER_DICTIONNAIRE "dictionnaire.txt"
#define FICHIER_SCORES       "scores.txt"

int charger_dictionnaire(const char *chemin, bintree_t *dict);

int ajouter_mot_fichier(const char *chemin, const char *mot);

liste_t charger_scores(const char *chemin);

int enregistrer_score(const char *chemin, const char *nom, int score,
                      int difficulte, int nb_mots);


element_t *creer_element(const char *texte, int score, int difficulte, int nb_mots)
{
    element_t *e = (element_t *)malloc(sizeof(element_t));
    if (e == NULL) {
        printf("Erreur : allocation memoire impossible (creer_element).\n");
        return NULL;
    }
    strcpy(e->texte, texte);
    e->score = score;
    e->difficulte = difficulte;
    e->nb_mots = nb_mots;
    e->suivant = NULL;
    return e;
}

int ajouter_fin(liste_t *liste, const char *texte, int score, int difficulte, int nb_mots)
{
    element_t *e = creer_element(texte, score, difficulte, nb_mots);
    element_t *courant;

    if (e == NULL)
        return 0;

    if (*liste == NULL) {
        *liste = e;
        return 1;
    }
    courant = *liste;
    while (courant->suivant != NULL)
        courant = courant->suivant;
    courant->suivant = e;
    return 1;
}

int inserer_trie(liste_t *liste, const char *texte, int score, int difficulte, int nb_mots)
{
    element_t *e = creer_element(texte, score, difficulte, nb_mots);
    element_t **p;

    if (e == NULL)
        return 0;

    
    p = liste;
    while (*p != NULL && (*p)->score >= score)
        p = &(*p)->suivant;

    e->suivant = *p;
    *p = e;
    return 1;
}

int rechercher_mot(liste_t liste, const char *texte)
{
    element_t *courant = liste;
    while (courant != NULL) {
        if (strcmp(courant->texte, texte) == 0)
            return 1;
        courant = courant->suivant;
    }
    return 0;
}

int taille_liste(liste_t liste)
{
    int n = 0;
    element_t *courant = liste;
    while (courant != NULL) {
        n++;
        courant = courant->suivant;
    }
    return n;
}

void afficher_mots_trouves(liste_t liste)
{
    element_t *courant = liste;
    if (courant == NULL) {
        printf("  (aucun mot trouve)\n");
        return;
    }
    while (courant != NULL) {
        printf("  - %-10s %3d pts\n", courant->texte, courant->score);
        courant = courant->suivant;
    }
}

void tronquer(liste_t *liste, int n)
{
    element_t *courant = *liste;
    int i;

    if (n <= 0) {
        free_list(*liste);
        *liste = NULL;
        return;
    }
    
    for (i = 1; i < n && courant != NULL; i++)
        courant = courant->suivant;

    if (courant != NULL) {
        free_list(courant->suivant);
        courant->suivant = NULL;
    }
}

void free_list(liste_t liste)
{
    element_t *courant = liste;
    element_t *suivant;
    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}

element_t *retirer_dernier(liste_t *liste)
{
    element_t *courant, *precedent = NULL;

    if (liste == NULL || *liste == NULL)
        return NULL;
    courant = *liste;
    while (courant->suivant != NULL) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (precedent == NULL)
        *liste = NULL;
    else
        precedent->suivant = NULL;
    return courant;
}

node_t *new_node(const char *mot)
{
    node_t *n = (node_t *)malloc(sizeof(node_t));
    if (n == NULL) {
        printf("Erreur : allocation memoire impossible (new_node).\n");
        return NULL;
    }
    strcpy(n->mot, mot);
    n->fils_gauche = NULL;
    n->fils_droit = NULL;
    return n;
}

bintree_t insert(bintree_t arbre, const char *mot, int *ajoute)
{
    int cmp;

    if (arbre == NULL) {
        node_t *n = new_node(mot);
        *ajoute = (n != NULL) ? 1 : -1;
        return n; 
    }

    cmp = strcmp(mot, arbre->mot);
    if (cmp < 0)
        arbre->fils_gauche = insert(arbre->fils_gauche, mot, ajoute);
    else if (cmp > 0)
        arbre->fils_droit = insert(arbre->fils_droit, mot, ajoute);
    else
        *ajoute = 0; 

    return arbre;
}

int existe_elt(bintree_t arbre, const char *mot)
{
    int cmp;

    if (arbre == NULL)
        return 0;

    cmp = strcmp(mot, arbre->mot);
    if (cmp == 0)
        return 1;
    if (cmp < 0)
        return existe_elt(arbre->fils_gauche, mot);
    return existe_elt(arbre->fils_droit, mot);
}

void parcours_infixe(bintree_t arbre, int *compteur)
{
    if (arbre == NULL)
        return;

    parcours_infixe(arbre->fils_gauche, compteur);

    printf("%-12s", arbre->mot);
    (*compteur)++;
    if (*compteur % NB_COLONNES == 0)
        printf("\n");

    parcours_infixe(arbre->fils_droit, compteur);
}

int nb_noeuds(bintree_t arbre)
{
    if (arbre == NULL)
        return 0;
    return 1 + nb_noeuds(arbre->fils_gauche) + nb_noeuds(arbre->fils_droit);
}

int hauteur(bintree_t arbre)
{
    int hg, hd;

    if (arbre == NULL)
        return 0;
    hg = hauteur(arbre->fils_gauche);
    hd = hauteur(arbre->fils_droit);
    return 1 + (hg > hd ? hg : hd);
}

int mot_formable(const char *mot, const int dispo[26])
{
    int restant[26];
    int i;

    
    for (i = 0; i < 26; i++)
        restant[i] = dispo[i];

    for (i = 0; mot[i] != '\0'; i++) {
        int idx = mot[i] - 'A';
        if (idx < 0 || idx >= 26)
            return 0; 
        restant[idx]--;
        if (restant[idx] < 0)
            return 0; 
    }
    return i > 0;
}

int mots_formables(bintree_t arbre, const int dispo[26], liste_t *resultat)
{
    int total = 0;
    int longueur;

    if (arbre == NULL)
        return 0;

    total += mots_formables(arbre->fils_gauche, dispo, resultat);

    longueur = (int)strlen(arbre->mot);
    if (longueur >= LONGUEUR_MIN_MOT && mot_formable(arbre->mot, dispo)) {
        if (inserer_trie(resultat, arbre->mot, longueur, 0, 0))
            total++;
    }

    total += mots_formables(arbre->fils_droit, dispo, resultat);
    return total;
}

void free_tree(bintree_t arbre)
{
    if (arbre == NULL)
        return;
    free_tree(arbre->fils_gauche);
    free_tree(arbre->fils_droit);
    free(arbre);
}

#define MIN_SOLUTIONS  3    
#define MAX_ESSAIS     500  
#define NB_MOTS_MANQUES 8   

static const char VOYELLES[]   = "EEEEEEAAAIIIOOUU";
static const char CONSONNES[]  = "RRRSSSTTTNNNLLLDDCCMMPPBFGHVJQXZ";

int lire_ligne(char *buf, int taille)
{
    int longueur, ligne_complete;

    if (fgets(buf, taille, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    longueur = (int)strlen(buf);
    ligne_complete = longueur > 0 && buf[longueur - 1] == '\n';
    while (longueur > 0 && (buf[longueur - 1] == '\n' || buf[longueur - 1] == '\r'))
        buf[--longueur] = '\0';
    if (!ligne_complete) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    return 1;
}

int normaliser_mot(char *mot)
{
    int debut = 0, fin = (int)strlen(mot), i;

    while (fin > 0 && isspace((unsigned char)mot[fin - 1]))
        fin--;
    while (debut < fin && isspace((unsigned char)mot[debut]))
        debut++;
    if (debut == fin) {
        mot[0] = '\0';
        return 0;
    }
    for (i = 0; debut + i < fin; i++)
        mot[i] = mot[debut + i];
    mot[i] = '\0';
    for (i = 0; mot[i] != '\0'; i++) {
        if (!isalpha((unsigned char)mot[i]))
            return 0;
        mot[i] = (char)toupper((unsigned char)mot[i]);
    }
    return 1;
}

int nb_lettres_difficulte(int difficulte)
{
    switch (difficulte) {
    case FACILE: return 9;
    case MOYEN:  return 7;
    default:     return 6;
    }
}

const char *nom_difficulte(int difficulte)
{
    switch (difficulte) {
    case FACILE: return "Facile";
    case MOYEN:  return "Moyen";
    default:     return "Difficile";
    }
}

static int nb_voyelles_difficulte(int difficulte)
{
    switch (difficulte) {
    case FACILE: return 4; 
    case MOYEN:  return 3; 
    default:     return 2; 
    }
}

static void tirer_lettres(tirage_t *t, int difficulte)
{
    /* Tirage cyclique, sans fonction aleatoire hors du cours. */
    static int numero = 0;
    int nb = nb_lettres_difficulte(difficulte);
    int nv = nb_voyelles_difficulte(difficulte);
    int nbv_pool = (int)sizeof VOYELLES - 1;
    int nbc_pool = (int)sizeof CONSONNES - 1;
    int i, iv = 0, ic = 0;

    t->nb = nb;
    for (i = 0; i < nb; i++) {
        if ((i + numero) % nb < nv)
            t->lettres[i] = VOYELLES[(numero + 3 * iv++) % nbv_pool];
        else
            t->lettres[i] = CONSONNES[(numero + 5 * ic++) % nbc_pool];
    }
    numero++;
    t->lettres[nb] = '\0';
    for (i = 0; i < 26; i++)
        t->dispo[i] = 0;
    for (i = 0; i < nb; i++)
        t->dispo[t->lettres[i] - 'A']++;
}

void generer_tirage(tirage_t *tirage, int difficulte, bintree_t dict)
{
    int essais = 0;
    liste_t solutions;

    do {
        tirer_lettres(tirage, difficulte);
        solutions = NULL;
        mots_formables(dict, tirage->dispo, &solutions);
        essais++;
        if (taille_liste(solutions) >= MIN_SOLUTIONS) {
            free_list(solutions);
            return;
        }
        free_list(solutions);
    } while (essais < MAX_ESSAIS);
    
}

void afficher_tirage(const tirage_t *tirage)
{
    int i;

    printf("\n  Lettres disponibles :\n  ");
    for (i = 0; i < tirage->nb; i++)
        printf("+---");
    printf("+\n  ");
    for (i = 0; i < tirage->nb; i++)
        printf("| %c ", tirage->lettres[i]);
    printf("|\n  ");
    for (i = 0; i < tirage->nb; i++)
        printf("+---");
    printf("+\n");
}

int calculer_points(const char *mot, const tirage_t *tirage)
{
    int longueur = (int)strlen(mot);
    int points = longueur * POINTS_PAR_LETTRE;

    if (longueur == tirage->nb)
        points += BONUS_TIRAGE_COMPLET;
    return points;
}

int init_joueur(joueur_t *joueur, const char *nom)
{
    if (joueur == NULL)
        return 0;
    strcpy(joueur->nom, nom);
    joueur->score = 0;
    joueur->nb_indices = 0;
    joueur->a_termine = 0;
    joueur->trouves = NULL;
    return 1;
}

void liberer_joueur(joueur_t *joueur)
{
    free_list(joueur->trouves);
    joueur->trouves = NULL;
}

static void afficher_aide_commandes(void)
{
    printf("\nCommandes pendant la manche :\n");
    printf("  <mot>  proposer un mot\n");
    printf("  ?      indice (longueur + premiere lettre d'un mot, -%d pts)\n", COUT_INDICE);
    printf("  !      revoir les lettres\n");
    printf("  *      terminer votre manche\n");
    printf("  -      annuler le dernier mot trouve\n");
}

static void donner_indice(joueur_t *j, liste_t solutions)
{
    element_t *e;
    int restants = 0;
    int cible, k;

    for (e = solutions; e != NULL; e = e->suivant)
        if (!rechercher_mot(j->trouves, e->texte))
            restants++;

    if (restants == 0) {
        printf("  Aucun indice possible : vous avez deja trouve tous les mots !\n");
        return;
    }

    cible = j->nb_indices % restants;
    k = 0;
    for (e = solutions; e != NULL; e = e->suivant) {
        if (rechercher_mot(j->trouves, e->texte))
            continue;
        if (k == cible)
            break;
        k++;
    }

    printf("  Indice : un mot de %d lettres commence par '%c'. (-%d pts)\n",
           (int)strlen(e->texte), e->texte[0], COUT_INDICE);

    j->score -= COUT_INDICE;
    if (j->score < 0)
        j->score = 0;
    j->nb_indices++;
}

static void traiter_mot(joueur_t *j, const char *mot, const tirage_t *t, bintree_t dict)
{
    int longueur = (int)strlen(mot);
    int points;

    if (longueur < LONGUEUR_MIN_MOT) {
        printf("  [X] Mot trop court (minimum %d lettres).\n", LONGUEUR_MIN_MOT);
    } else if (rechercher_mot(j->trouves, mot)) {
        printf("  [X] Vous avez deja trouve %s.\n", mot);
    } else if (!mot_formable(mot, t->dispo)) {
        printf("  [X] %s ne peut pas etre forme avec les lettres du tirage.\n", mot);
    } else if (!existe_elt(dict, mot)) {
        printf("  [X] %s n'existe pas dans le dictionnaire.\n", mot);
    } else {
        points = calculer_points(mot, t);
        if (!ajouter_fin(&j->trouves, mot, points, 0, 0)) {
            printf("  Erreur memoire : le mot n'a pas pu etre enregistre.\n");
            return;
        }
        j->score += points;
        printf("  [OK] %s : +%d points !\n", mot, points);
        if (longueur == t->nb)
            printf("  *** Bravo, toutes les lettres sont utilisees (bonus %d) ! ***\n",
                   BONUS_TIRAGE_COMPLET);
    }
}

static void tour_joueur(joueur_t *j, const tirage_t *t, bintree_t dict, liste_t solutions)
{
    char saisie[64];

    while (1) {
        printf("\n[%s | %d pts] Mot ou commande (? ! - *) > ", j->nom, j->score);

        if (!lire_ligne(saisie, (int)sizeof saisie)) {
            printf("\nFin de la saisie : manche terminee pour %s.\n", j->nom);
            j->a_termine = 1;
            return;
        }

        if (saisie[0] == '*') {
            printf("  %s termine sa manche.\n", j->nom);
            j->a_termine = 1;
            return;
        }
        if (saisie[0] == '?') {
            donner_indice(j, solutions);
            continue;
        }
        if (saisie[0] == '!') {
            afficher_tirage(t);
            continue;
        }
        if (saisie[0] == '-') {
            element_t *dernier = retirer_dernier(&j->trouves);
            if (dernier == NULL) {
                printf("  Aucun mot a annuler.\n");
            } else {
                j->score -= dernier->score;
                free(dernier);
                printf("  Dernier mot annule. Score actuel : %d points.\n", j->score);
            }
            continue;
        }

        if (!normaliser_mot(saisie)) {
            printf("  Saisie invalide : lettres de A a Z uniquement, sans espace ni chiffre.\n");
            continue;
        }

        traiter_mot(j, saisie, t, dict);
        return;
    }
}

static int trouve_par_un_joueur(const joueur_t joueurs[], int nb_joueurs, const char *mot)
{
    int i;
    for (i = 0; i < nb_joueurs; i++)
        if (rechercher_mot(joueurs[i].trouves, mot))
            return 1;
    return 0;
}

static void afficher_recapitulatif(const joueur_t joueurs[], int nb_joueurs,
                                   const tirage_t *t, liste_t solutions)
{
    int i, manques = 0, affiches = 0;
    element_t *e;

    printf("\n=========================================================\n");
    printf("                    FIN DE LA MANCHE\n");
    printf("=========================================================\n");
    printf("Tirage : %s\n", t->lettres);

    for (i = 0; i < nb_joueurs; i++) {
        printf("\n--- %s : %d points | %d mot(s) | %d indice(s) ---\n",
               joueurs[i].nom, joueurs[i].score,
               taille_liste(joueurs[i].trouves), joueurs[i].nb_indices);
        afficher_mots_trouves(joueurs[i].trouves);
    }

    if (nb_joueurs == 2) {
        printf("\n--- RESULTAT DU DUEL ---\n");
        if (joueurs[0].score > joueurs[1].score)
            printf("Vainqueur : %s (%d pts contre %d pts) !\n",
                   joueurs[0].nom, joueurs[0].score, joueurs[1].score);
        else if (joueurs[1].score > joueurs[0].score)
            printf("Vainqueur : %s (%d pts contre %d pts) !\n",
                   joueurs[1].nom, joueurs[1].score, joueurs[0].score);
        else
            printf("Egalite parfaite : %d points chacun !\n", joueurs[0].score);
    }

    
    for (e = solutions; e != NULL; e = e->suivant)
        if (!trouve_par_un_joueur(joueurs, nb_joueurs, e->texte))
            manques++;

    printf("\n--- SOLVEUR : %d mot(s) possible(s) au total ---\n", taille_liste(solutions));
    if (manques == 0) {
        printf("Aucun mot manque : vous avez tout trouve, bravo !\n");
    } else {
        printf("Meilleurs mots manques (%d au total) :\n", manques);
        for (e = solutions; e != NULL && affiches < NB_MOTS_MANQUES; e = e->suivant) {
            if (trouve_par_un_joueur(joueurs, nb_joueurs, e->texte))
                continue;
            printf("  - %-10s (%d lettres, %d pts)\n", e->texte, e->score,
                   calculer_points(e->texte, t));
            affiches++;
        }
    }
    printf("=========================================================\n");
}

void jouer_partie(bintree_t dict, int difficulte, int nb_joueurs, joueur_t joueurs[])
{
    tirage_t tirage;
    liste_t solutions = NULL;
    int actifs = nb_joueurs, i = 0;

    generer_tirage(&tirage, difficulte, dict);
    mots_formables(dict, tirage.dispo, &solutions);
    printf("\n=========================================================\n");
    printf("  MANCHE %s - %d lettres - %s\n", nom_difficulte(difficulte),
           tirage.nb, nb_joueurs == 2 ? "mode DUEL" : "mode SOLO");
    printf("=========================================================\n");
    afficher_tirage(&tirage);
    afficher_aide_commandes();

    while (actifs > 0) {
        joueur_t *courant = &joueurs[i];
        if (!courant->a_termine) {
            if (nb_joueurs > 1)
                printf("\n>>> Au tour de %s <<<\n", courant->nom);
            tour_joueur(courant, &tirage, dict, solutions);
            if (courant->a_termine)
                actifs--;
        }
        i = (i + 1) % nb_joueurs;
    }
    afficher_recapitulatif(joueurs, nb_joueurs, &tirage, solutions);
    free_list(solutions);
}

int charger_dictionnaire(const char *chemin, bintree_t *dict)
{
    FILE *f = fopen(chemin, "r");
    char ligne[128];
    int nb = 0;

    if (f == NULL)
        return -1;

    while (fgets(ligne, sizeof ligne, f) != NULL) {
        int longueur;

        
        if (strchr(ligne, '\n') == NULL && !feof(f)) {
            int c;
            while ((c = fgetc(f)) != '\n' && c != EOF) {
                
            }
            continue;
        }

        if (!normaliser_mot(ligne))
            continue; 

        longueur = (int)strlen(ligne);
        if (longueur >= LONGUEUR_MIN_MOT && longueur < TAILLE_MOT) {
            int ajoute = 0;
            *dict = insert(*dict, ligne, &ajoute);
            if (ajoute == 1) {
                nb++;
            } else if (ajoute < 0) {
                fclose(f);
                return -1; 
            }
        }
    }

    fclose(f);
    return nb;
}

int ajouter_mot_fichier(const char *chemin, const char *mot)
{
    FILE *f;
    int ok = 1;

    if (chemin == NULL || mot == NULL)
        return 0;
    f = fopen(chemin, "a");
    if (f == NULL)
        return 0;
    if (fprintf(f, "\n%s\n", mot) < 0)
        ok = 0;
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

liste_t charger_scores(const char *chemin)
{
    FILE *f = fopen(chemin, "r");
    liste_t scores = NULL;
    char nom[TAILLE_TEXTE];
    int score, difficulte, nb_mots;

    if (f == NULL)
        return NULL;
    while (fscanf(f, " %49[^;];%d;%d;%d", nom, &score, &difficulte, &nb_mots) == 4) {
        if (!inserer_trie(&scores, nom, score, difficulte, nb_mots))
            break;
        tronquer(&scores, MAX_SCORES);
    }
    fclose(f);
    return scores;
}

int enregistrer_score(const char *chemin, const char *nom, int score,
                      int difficulte, int nb_mots)
{
    FILE *f;
    char nom_propre[TAILLE_TEXTE];
    int i, ok = 1;

    if (chemin == NULL || nom == NULL)
        return 0;
    strcpy(nom_propre, nom);
    for (i = 0; nom_propre[i] != '\0'; i++)
        if (nom_propre[i] == ';')
            nom_propre[i] = '_';
    /* Le mode ajout conserve les anciens scores. */
    f = fopen(chemin, "a");
    if (f == NULL)
        return 0;
    if (fprintf(f, "%s;%d;%d;%d\n", nom_propre, score, difficulte, nb_mots) < 0)
        ok = 0;
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

static int lire_entier(const char *invite, int min, int max)
{
    char buf[64], *p;
    int chiffres, valeur;

    while (1) {
        printf("%s", invite);
        if (!lire_ligne(buf, (int)sizeof buf))
            return -1;
        p = buf;
        while (isspace((unsigned char)*p)) p++;
        if (*p == '+' || *p == '-') p++;
        chiffres = 0;
        while (isdigit((unsigned char)*p)) { p++; chiffres++; }
        while (isspace((unsigned char)*p)) p++;
        if (chiffres > 0 && chiffres <= 9 && *p == '\0') {
            valeur = atoi(buf);
            if (valeur >= min && valeur <= max)
                return valeur;
        }
        printf("  Choix invalide : entrez un nombre entre %d et %d.\n", min, max);
    }
}

static void lire_nom(const char *invite, const char *defaut, char *nom, int taille)
{
    char buf[64];
    int debut = 0, fin, i;

    printf("%s", invite);
    if (!lire_ligne(buf, (int)sizeof buf))
        buf[0] = '\0';
    fin = (int)strlen(buf);
    while (fin > 0 && isspace((unsigned char)buf[fin - 1])) fin--;
    while (debut < fin && isspace((unsigned char)buf[debut])) debut++;
    if (debut == fin) {
        for (i = 0; i < taille - 1 && defaut[i] != '\0'; i++)
            nom[i] = defaut[i];
    } else {
        for (i = 0; i < taille - 1 && debut < fin; i++, debut++)
            nom[i] = buf[debut];
    }
    nom[i] = '\0';
}

static void afficher_regles(void)
{
    printf("\n================ REGLES DU JEU ================\n");
    printf("Un tirage de lettres vous est propose. Formez le plus de mots\n");
    printf("valides possible : chaque mot doit etre compose uniquement des\n");
    printf("lettres du tirage (chaque lettre utilisable autant de fois\n");
    printf("qu'elle apparait) et exister dans le dictionnaire.\n\n");
    printf("Points : %d par lettre, +%d si le mot utilise toutes les lettres.\n",
           POINTS_PAR_LETTRE, BONUS_TIRAGE_COMPLET);
    printf("Un indice coute %d points.\n\n", COUT_INDICE);
    printf("Niveaux : Facile = 9 lettres, Moyen = 7 lettres, Difficile = 6 lettres.\n\n");
    printf("Mode Duel : deux joueurs jouent a tour de role sur le MEME tirage ;\n");
    printf("chacun a sa propre liste de mots. Le meilleur score gagne.\n");
    printf("Commandes en jeu : <mot>, ? (indice), ! (revoir les lettres), * (terminer).\n");
    printf("===============================================\n");
}

static void afficher_hall_of_fame(void)
{
    liste_t scores = charger_scores(FICHIER_SCORES);
    element_t *e;
    int rang = 1;

    printf("\n================== HALL OF FAME (TOP 10) ==================\n");
    if (scores == NULL) {
        printf("Aucun score enregistre pour le moment.\n");
        return;
    }

    printf("%-5s %-20s %-8s %-10s %s\n", "Rang", "Joueur", "Score", "Niveau", "Mots");
    printf("-----------------------------------------------------------\n");
    for (e = scores; e != NULL && rang <= 10; e = e->suivant, rang++)
        printf("%-5d %-20s %-8d %-10s %d\n", rang, e->texte, e->score,
               nom_difficulte(e->difficulte), e->nb_mots);
    printf("===========================================================\n");

    free_list(scores);
}

static void menu_dictionnaire(bintree_t *dict)
{
    int choix;

    do {
        printf("\n------------- DICTIONNAIRE -------------\n");
        printf("1. Rechercher un mot\n");
        printf("2. Afficher tous les mots (ordre alphabetique)\n");
        printf("3. Statistiques\n");
        printf("4. Ajouter un mot\n");
        printf("0. Retour\n");
        choix = lire_entier("Votre choix : ", 0, 4);
        if (choix < 0)
            return; 

        if (choix == 1) {
            char mot[64];
            printf("Mot a rechercher : ");
            if (!lire_ligne(mot, (int)sizeof mot))
                return;
            if (!normaliser_mot(mot))
                printf("  Saisie invalide : lettres de A a Z uniquement.\n");
            else if (existe_elt(*dict, mot))
                printf("  %s est present dans le dictionnaire.\n", mot);
            else
                printf("  %s est absent du dictionnaire.\n", mot);
        } else if (choix == 2) {
            int compteur = 0;
            printf("\nDictionnaire (parcours infixe de l'ABR) :\n\n");
            parcours_infixe(*dict, &compteur);
            if (compteur % NB_COLONNES != 0)
                printf("\n");
            printf("\n(%d mots)\n", compteur);
        } else if (choix == 3) {
            int n = nb_noeuds(*dict);
            int h = hauteur(*dict);
            int hmin = 0;
            long capacite = 1;

            
            while (capacite - 1 < n) {
                capacite *= 2;
                hmin++;
            }
            printf("\n  Nombre total de mots : %d\n", n);
            printf("  Hauteur de l'arbre   : %d niveaux\n", h);
            printf("  (hauteur minimale theorique pour %d mots : %d)\n", n, hmin);
        } else if (choix == 4) {
            char mot[64];

            printf("Nouveau mot (lettres A-Z, sans accent) : ");
            if (!lire_ligne(mot, (int)sizeof mot))
                return;
            if (!normaliser_mot(mot)) {
                printf("  Saisie invalide : lettres de A a Z uniquement.\n");
            } else if (strlen(mot) < LONGUEUR_MIN_MOT || strlen(mot) >= TAILLE_MOT) {
                printf("  Le mot doit avoir entre %d et %d lettres.\n",
                       LONGUEUR_MIN_MOT, TAILLE_MOT - 1);
            } else if (existe_elt(*dict, mot)) {
                printf("  %s existe deja dans le dictionnaire.\n", mot);
            } else {
                node_t *nouveau = new_node(mot);
                if (nouveau == NULL) {
                    printf("  Erreur memoire : mot non ajoute.\n");
                } else if (!ajouter_mot_fichier(FICHIER_DICTIONNAIRE, mot)) {
                    free(nouveau);
                    printf("  Erreur : impossible d'ecrire dans %s. Mot non ajoute.\n",
                           FICHIER_DICTIONNAIRE);
                } else {
                    bintree_t *position = dict;
                    while (*position != NULL) {
                        if (strcmp(mot, (*position)->mot) < 0)
                            position = &(*position)->fils_gauche;
                        else
                            position = &(*position)->fils_droit;
                    }
                    *position = nouveau;
                    printf("  %s ajoute au dictionnaire (fichier mis a jour).\n", mot);
                }
            }
        }
    } while (choix != 0);
}

static void lancer_partie(bintree_t dict, int nb_joueurs)
{
    joueur_t joueurs[2];
    int difficulte;
    int i;

    printf("\nNiveau de difficulte :\n");
    printf("  1. Facile    (9 lettres)\n");
    printf("  2. Moyen     (7 lettres)\n");
    printf("  3. Difficile (6 lettres)\n");
    difficulte = lire_entier("Votre choix : ", 1, 3);
    if (difficulte < 0)
        return; 

    if (nb_joueurs == 1) {
        char nom[TAILLE_NOM];
        lire_nom("Votre nom (Entree = Joueur) : ", "Joueur", nom, sizeof nom);
        if (!init_joueur(&joueurs[0], nom)) {
            printf("Impossible de demarrer la partie : memoire insuffisante.\n");
            return;
        }
    } else {
        char nom1[TAILLE_NOM];
        char nom2[TAILLE_NOM];
        lire_nom("Nom du joueur 1 (Entree = Joueur 1) : ", "Joueur 1", nom1, sizeof nom1);
        lire_nom("Nom du joueur 2 (Entree = Joueur 2) : ", "Joueur 2", nom2, sizeof nom2);
        if (!init_joueur(&joueurs[0], nom1)) {
            printf("Impossible de demarrer la partie : memoire insuffisante.\n");
            return;
        }
        if (!init_joueur(&joueurs[1], nom2)) {
            liberer_joueur(&joueurs[0]);
            printf("Impossible de demarrer la partie : memoire insuffisante.\n");
            return;
        }
    }

    jouer_partie(dict, difficulte, nb_joueurs, joueurs);

    
    for (i = 0; i < nb_joueurs; i++) {
        int nb_mots = taille_liste(joueurs[i].trouves);
        if (nb_mots > 0) {
            if (!enregistrer_score(FICHIER_SCORES, joueurs[i].nom, joueurs[i].score,
                                   difficulte, nb_mots))
                printf("Attention : le score de %s n'a pas pu etre sauvegarde.\n",
                       joueurs[i].nom);
        }
        liberer_joueur(&joueurs[i]);
    }
}

int main(void)
{
    bintree_t dict = NULL;
    int nb_mots;
    int choix;

    nb_mots = charger_dictionnaire(FICHIER_DICTIONNAIRE, &dict);
    if (nb_mots < 0) {
        printf("Erreur : impossible de charger '%s' "
               "(fichier introuvable ou memoire insuffisante).\n",
               FICHIER_DICTIONNAIRE);
        free_tree(dict);
        return 1;
    }
    if (nb_mots == 0) {
        printf("Erreur : le dictionnaire '%s' est vide.\n", FICHIER_DICTIONNAIRE);
        free_tree(dict);
        return 1;
    }

    printf("=========================================\n");
    printf("        05 | DUEL DES MOTS\n");
    printf("=========================================\n");
    printf("Dictionnaire charge : %d mots.\n", nb_mots);

    do {
        printf("\n-------------- MENU PRINCIPAL --------------\n");
        printf("1. Jouer en Solo\n");
        printf("2. Jouer en Duel (2 joueurs)\n");
        printf("3. Dictionnaire (consulter / ajouter un mot)\n");
        printf("4. Hall of Fame (Top 10)\n");
        printf("5. Regles du jeu\n");
        printf("0. Quitter\n");
        choix = lire_entier("Votre choix : ", 0, 5);

        switch (choix) {
        case 1: lancer_partie(dict, 1);   break;
        case 2: lancer_partie(dict, 2);   break;
        case 3: menu_dictionnaire(&dict); break;
        case 4: afficher_hall_of_fame();  break;
        case 5: afficher_regles();        break;
        default: break; 
        }
    } while (choix > 0);

    free_tree(dict);
    printf("\nA bientot !\n");
    return 0;
}
