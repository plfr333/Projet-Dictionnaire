#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE_MOT    50    /* taille mot ou traduction */
#define TAILLE_DEF    200   /* taille définition */
#define TAILLE_LIGNE  600   /* taille ligne du fichier */

/* Un mot : 3 infos */
typedef struct {
    char francais[TAILLE_MOT];
    char definition[TAILLE_DEF];
    char anglais[TAILLE_MOT];
} Mot;

/* Tableau dynamique de mots */
typedef struct {
    Mot *mots;      /* tableau (malloc) */
    int taille;     /* nombre de mots */
    int capacite;   /* nombre de cases */
} Dictionnaire;


/* ===================== Les textes ===================== */

/* 1 si caractère à enlever */
int estEspace(char caractere)
{
    return caractere == ' ' || caractere == '\n' || caractere == '\r';
}

/* Enlève espaces début et fin */
void nettoyer(char texte[])
{
    int debut = 0;              /* premier caractère utile */
    int fin = strlen(texte);    /* après dernier caractère */
    int position;

    /* saute espaces du début */
    while (estEspace(texte[debut])) {
        debut++;
    }

    /* ignore espaces de fin */
    while (fin > debut && estEspace(texte[fin - 1])) {
        fin--;
    }

    /* décale texte au début */
    for (position = 0; position < fin - debut; position++) {
        texte[position] = texte[debut + position];
    }

    /* fin de chaîne */
    texte[position] = '\0';
}

/* Lit une ligne (clavier ou fichier). 0 si rien à lire */
int lireLigne(FILE *fichier, char texte[], int taille)
{
    if (fgets(texte, taille, fichier) == NULL) {
        texte[0] = '\0';    /* texte vide */
        return 0;
    }
    nettoyer(texte);        /* enlève aussi \n */
    return 1;
}

/* 1 si texte contient ':' */
int contientDeuxPoints(char texte[])
{
    int i;

    for (i = 0; texte[i] != '\0'; i++) {
        if (texte[i] == ':') {
            return 1;
        }
    }
    return 0;
}

/* Pose question, recommence si vide ou ':' */
void saisirTexte(char question[], char reponse[], int taille)
{
    int correct = 0;    /* 1 si réponse valide */

    while (correct == 0) {
        printf("%s", question);

        if (lireLigne(stdin, reponse, taille) == 0) {
            return;     /* rien à lire : abandon */
        }

        if (reponse[0] == '\0' || contientDeuxPoints(reponse)) {
            printf("Saisie invalide (vide ou avec ':').\n");
        } else {
            correct = 1;
        }
    }
}


/* ===================== La mémoire ===================== */

/* Range mot, agrandit tableau si plein */
Dictionnaire modifierTailleTableau(Dictionnaire d, Mot nouveauMot)
{
    Mot *plusGrand;

    /* tableau plein : double taille */
    if (d.taille == d.capacite) {
        plusGrand = realloc(d.mots, 2 * d.capacite * sizeof(Mot));
        if (plusGrand == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            return d;    /* garde ancien tableau */
        }
        d.mots = plusGrand;
        d.capacite = 2 * d.capacite;
    }

    d.mots[d.taille] = nouveauMot;    /* range mot */
    d.taille++;                       /* un mot de plus */
    return d;
}


/* ===================== Le fichier ===================== */

/* Copie morceau jusqu'à ':', renvoie position suivante */
int extrairePartie(char ligne[], int position, char partie[], int taille)
{
    int i = 0;    /* position dans "partie" */

    while (ligne[position] != '\0' && ligne[position] != ':') {
        if (i < taille - 1) {       /* évite débordement */
            partie[i] = ligne[position];
            i++;
        }
        position++;
    }
    partie[i] = '\0';
    nettoyer(partie);               /* enlève espaces */

    if (ligne[position] == ':') {
        position++;                 /* saute ':' */
    }
    return position;
}

/* Charge dict.txt */
Dictionnaire charger(Dictionnaire d)
{
    FILE *pf = NULL;
    char ligne[TAILLE_LIGNE];
    Mot m;
    int position;
    int tailleAvant;

    pf = fopen("dict.txt", "r");    /* lecture */
    if (pf == NULL) {
        printf("dict.txt introuvable : le dictionnaire est vide.\n");
        return d;
    }

    /* une ligne = un mot */
    while (lireLigne(pf, ligne, TAILLE_LIGNE) == 1) {
        position = extrairePartie(ligne, 0, m.francais, TAILLE_MOT);
        position = extrairePartie(ligne, position, m.definition, TAILLE_DEF);
        extrairePartie(ligne, position, m.anglais, TAILLE_MOT);

        /* garde si 3 morceaux */
        if (m.francais[0] != '\0' && m.definition[0] != '\0' && m.anglais[0] != '\0') {
            tailleAvant = d.taille;
            d = modifierTailleTableau(d, m);

            /* échec : abandon sans perdre de mots */
            if (d.taille == tailleAvant) {
                free(d.mots);
                d.mots = NULL;
                fclose(pf);
                pf = NULL;
                return d;
            }
        } else if (ligne[0] != '\0') {
            printf("Ligne incorrecte (elle sera effacee) : %s\n", ligne);
        }
    }

    fclose(pf);
    pf = NULL;
    return d;
}

/* Réécrit fichier */
void sauvegarder(Dictionnaire d)
{
    FILE *pf = NULL;
    int i;

    pf = fopen("dict.txt", "w");    /* écriture (écrase) */
    if (pf == NULL) {
        printf("Erreur : impossible d'ecrire dans dict.txt\n");
        return;
    }

    for (i = 0; i < d.taille; i++) {
        fprintf(pf, "%s : %s : %s\n", d.mots[i].francais,
                d.mots[i].definition, d.mots[i].anglais);
    }

    fclose(pf);
    pf = NULL;
}


/* ================= Les options du menu ================= */

/* Choix 1 : affiche mots */
void afficherDictionnaire(Dictionnaire d)
{
    int i;

    if (d.taille == 0) {
        printf("Le dictionnaire est vide.\n");
    } else {
        for (i = 0; i < d.taille; i++) {
            printf("\n%s\n", d.mots[i].francais);
            printf("   Definition : %s\n", d.mots[i].definition);
            printf("   Anglais    : %s\n", d.mots[i].anglais);
        }
    }
}

/* Choix 2 : ajoute mot */
Dictionnaire ajouterMot(Dictionnaire d)
{
    Mot m;
    int tailleAvant;
    int i;

    saisirTexte("Mot en francais : ", m.francais, TAILLE_MOT);

    /* refuse les doublons */
    for (i = 0; i < d.taille; i++) {
        if (strcmp(d.mots[i].francais, m.francais) == 0) {
            printf("Ce mot existe deja.\n");
            return d;
        }
    }

    saisirTexte("Definition : ", m.definition, TAILLE_DEF);
    saisirTexte("Traduction en anglais : ", m.anglais, TAILLE_MOT);

    /* saisie interrompue */
    if (m.francais[0] == '\0' || m.definition[0] == '\0' || m.anglais[0] == '\0') {
        return d;
    }

    tailleAvant = d.taille;
    d = modifierTailleTableau(d, m);

    /* sauvegarde si ajout réussi */
    if (d.taille > tailleAvant) {
        sauvegarder(d);
        printf("Mot ajoute.\n");
    }
    return d;
}

/* Renvoie case du mot (-1 si absent) */
int demanderMot(Dictionnaire d)
{
    char mot[TAILLE_MOT];
    int i;

    saisirTexte("Mot en francais : ", mot, TAILLE_MOT);

    for (i = 0; i < d.taille; i++) {
        if (strcmp(d.mots[i].francais, mot) == 0) {    /* 0 = identiques */
            return i;
        }
    }

    printf("Ce mot n'est pas dans le dictionnaire.\n");
    return -1;
}

/* Choix 3 : supprime mot */
Dictionnaire supprimerMot(Dictionnaire d)
{
    int i = demanderMot(d);
    int j;

    if (i != -1) {
        /* recule mots suivants */
        for (j = i; j < d.taille - 1; j++) {
            d.mots[j] = d.mots[j + 1];
        }
        d.taille--;       /* un mot de moins */
        sauvegarder(d);    /* maj fichier */
        printf("Mot supprime.\n");
    }
    return d;
}

/* Choix 4 : affiche définition */
void afficherDefinition(Dictionnaire d)
{
    int i = demanderMot(d);

    if (i != -1) {
        printf("Definition : %s\n", d.mots[i].definition);
    }
}

/* Choix 5 : affiche traduction */
void afficherTraduction(Dictionnaire d)
{
    int i = demanderMot(d);

    if (i != -1) {
        printf("Traduction : %s\n", d.mots[i].anglais);
    }
}

/* Affiche menu */
void afficherMenu()
{
    printf("\n===== DICTIONNAIRE FRANCAIS - ANGLAIS =====\n");
    printf("Afficher dictionnaire en entier           [1]\n");
    printf("Ajouter un mot                            [2]\n");
    printf("Supprimer un mot                          [3]\n");
    printf("Afficher la definition d'un mot           [4]\n");
    printf("Afficher la traduction d'un mot           [5]\n");
    printf("Sauvegarder et quitter                    [6]\n");
    printf("Votre choix : ");
}


/* ================= Programme principal ================= */

int main(void)
{
    Dictionnaire dico;
    char saisie[TAILLE_MOT];
    int continuer = 1;    /* 0 pour quitter */

    /* réserve 5 cases */
    dico.taille = 0;
    dico.capacite = 5;
    dico.mots = malloc(dico.capacite * sizeof(Mot));
    if (dico.mots == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return 1;
    }

    /* charge fichier */
    dico = charger(dico);
    if (dico.mots == NULL) {
        return 1;    /* échec chargement */
    }

    /* boucle du menu */
    while (continuer == 1) {
        afficherMenu();

        /* rien à lire : quitte */
        if (lireLigne(stdin, saisie, TAILLE_MOT) == 0) {
            saisie[0] = '6';
            saisie[1] = '\0';
        }

        /* 0 = identiques */
        if (strcmp(saisie, "1") == 0) {
            afficherDictionnaire(dico);
        } else if (strcmp(saisie, "2") == 0) {
            dico = ajouterMot(dico);
        } else if (strcmp(saisie, "3") == 0) {
            dico = supprimerMot(dico);
        } else if (strcmp(saisie, "4") == 0) {
            afficherDefinition(dico);
        } else if (strcmp(saisie, "5") == 0) {
            afficherTraduction(dico);
        } else if (strcmp(saisie, "6") == 0) {
            sauvegarder(dico);
            printf("Au revoir !\n");
            continuer = 0;    /* sort de boucle */
        } else {
            printf("Choix invalide.\n");
        }
    }

    free(dico.mots);    /* libère mémoire */
    return 0;
}
