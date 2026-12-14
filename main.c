#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE_MAX 100

/* ---------- Structure des données ---------- */
typedef struct {
    char mot[TAILLE_MAX];
    char definition[TAILLE_MAX * 3];
    char traduction[TAILLE_MAX];
} Entree;

typedef struct {
    Entree *tab;      /* tableau dynamique */
    int taille;       /* nombre de mots actuellement stockés */
    int capacite;     /* capacité actuelle du tableau */
} Dictionnaire;

/* ---------- Fonctions à écrire (étapes suivantes) ---------- */
void chargerDictionnaire(Dictionnaire *d, const char *fichier)
{
    /* TODO : lire dict.txt, séparer avec ':' , remplir d->tab */
    (void)d; (void)fichier;
}

void afficherDictionnaire(const Dictionnaire *d)
{
    /* TODO */
    (void)d;
    printf("[A faire] Affichage du dictionnaire\n");
}

void ajouterMot(Dictionnaire *d)
{
    /* TODO : demander mot, définition, traduction + realloc si plein */
    (void)d;
    printf("[A faire] Ajout d'un mot\n");
}

void supprimerMot(Dictionnaire *d)
{
    /* TODO */
    (void)d;
    printf("[A faire] Suppression d'un mot\n");
}

void afficherDefinition(const Dictionnaire *d)
{
    /* TODO */
    (void)d;
    printf("[A faire] Affichage de la définition\n");
}

void afficherTraduction(const Dictionnaire *d)
{
    /* TODO */
    (void)d;
    printf("[A faire] Affichage de la traduction\n");
}

void sauvegarderDictionnaire(const Dictionnaire *d, const char *fichier)
{
    /* TODO : réécrire dict.txt */
    (void)d; (void)fichier;
    printf("[A faire] Sauvegarde dans %s\n", fichier);
}

/* ---------- Interface ---------- */
void afficherMenu(void)
{
    printf("\n==============================================\n");
    printf("      DICTIONNAIRE BILINGUE  FR <-> EN\n");
    printf("==============================================\n");
    printf("  1. Afficher le dictionnaire complet\n");
    printf("  2. Ajouter un mot\n");
    printf("  3. Supprimer un mot\n");
    printf("  4. Afficher la definition d'un mot\n");
    printf("  5. Afficher la traduction d'un mot\n");
    printf("  6. Sauvegarder et quitter\n");
    printf("----------------------------------------------\n");
    printf("Votre choix : ");
}

/* Lit un entier proprement (évite les boucles infinies si on tape une lettre) */
int lireChoix(void)
{
    char ligne[32];
    int choix;

    if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        return -1;
    if (sscanf(ligne, "%d", &choix) != 1)
        return -1;
    return choix;
}

int main(void)
{
    Dictionnaire dico;
    int choix;

    /* Initialisation du tableau dynamique */
    dico.capacite = 10;
    dico.taille = 0;
    dico.tab = malloc(dico.capacite * sizeof(Entree));
    if (dico.tab == NULL) {
        printf("Erreur d'allocation memoire.\n");
        return 1;
    }

    chargerDictionnaire(&dico, "dict.txt");

    do {
        afficherMenu();
        choix = lireChoix();

        switch (choix) {
            case 1: afficherDictionnaire(&dico); break;
            case 2: ajouterMot(&dico);           break;
            case 3: supprimerMot(&dico);         break;
            case 4: afficherDefinition(&dico);   break;
            case 5: afficherTraduction(&dico);   break;
            case 6:
                sauvegarderDictionnaire(&dico, "dict.txt");
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide, tapez un nombre entre 1 et 6.\n");
        }
    } while (choix != 6);

    free(dico.tab);
    return 0;
}

