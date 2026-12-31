/* =========================================================
   projet.c : gestionnaire d'un dictionnaire français-anglais
   Chaque ligne de dict.txt :  mot : definition : traduction
   ========================================================= */

#include <stdio.h>    /* printf, fgets, fopen, fprintf, fclose */
#include <stdlib.h>   /* malloc, realloc, free, atoi */
#include <string.h>   /* strlen, strcmp */

#define TAILLE_MOT    50    /* place pour un mot ou une traduction */
#define TAILLE_DEF    200   /* place pour une définition */
#define TAILLE_LIGNE  600   /* place pour une ligne du fichier */

/* Un mot du dictionnaire : ses 3 informations */
typedef struct {
    char francais[TAILLE_MOT];
    char definition[TAILLE_DEF];
    char anglais[TAILLE_MOT];
} Mot;

/* Le dictionnaire : un tableau dynamique de mots */
typedef struct {
    Mot *mots;      /* le tableau (réservé avec malloc) */
    int taille;     /* nombre de mots rangés */
    int capacite;   /* nombre de cases réservées */
} Dictionnaire;


/* ===================== Les textes ===================== */

/* Renvoie 1 si le caractère est à enlever, 0 sinon */
int estEspace(char caractere)
{
    return caractere == ' ' || caractere == '\n' || caractere == '\r';
}

/* Enlève les espaces au début et à la fin du texte */
void nettoyer(char texte[])
{
    int debut = 0;              /* premier caractère utile */
    int fin = strlen(texte);    /* case juste après le dernier caractère */
    int position;

    /* on avance tant qu'il y a des espaces au début */
    while (estEspace(texte[debut])) {
        debut++;
    }

    /* on recule tant qu'il y a des espaces à la fin */
    while (fin > debut && estEspace(texte[fin - 1])) {
        fin--;
    }

    /* on recopie la partie utile au début du tableau */
    for (position = 0; position < fin - debut; position++) {
        texte[position] = texte[debut + position];
    }

    /* on marque la fin de la chaîne */
    texte[position] = '\0';
}

/* Lit une ligne au clavier (stdin) ou dans un fichier.
   Renvoie 0 s'il n'y a plus rien à lire, 1 sinon. */
int lireLigne(FILE *fichier, char texte[], int taille)
{
    if (fgets(texte, taille, fichier) == NULL) {
        texte[0] = '\0';    /* texte vide */
        return 0;
    }
    nettoyer(texte);        /* enlève aussi le retour à la ligne */
    return 1;
}

/* Renvoie 1 si le texte contient ':' (notre séparateur), 0 sinon */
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

/* Affiche une question et lit la réponse.
   On recommence si la réponse est vide ou contient ':' */
void saisirTexte(char question[], char reponse[], int taille)
{
    int correct = 0;    /* passe à 1 quand la réponse est bonne */

    while (correct == 0) {
        printf("%s", question);

        if (lireLigne(stdin, reponse, taille) == 0) {
            return;     /* plus rien à lire : on abandonne */
        }

        if (reponse[0] == '\0' || contientDeuxPoints(reponse)) {
            printf("Saisie invalide (vide ou avec ':').\n");
        } else {
            correct = 1;
        }
    }
}


/* ===================== La mémoire ===================== */

/* Ajoute un mot à la fin du tableau et renvoie le dictionnaire modifié */
Dictionnaire ajouterDansTableau(Dictionnaire d, Mot nouveauMot)
{
    /* le tableau est plein : on double sa taille */
    if (d.taille == d.capacite) {
        d.capacite = 2 * d.capacite;
        d.mots = realloc(d.mots, d.capacite * sizeof(Mot));
        if (d.mots == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            exit(1);    /* on arrête le programme */
        }
    }

    d.mots[d.taille] = nouveauMot;    /* on range le mot */
    d.taille++;                       /* un mot de plus */
    return d;
}


/* ===================== Le fichier ===================== */

/* Copie dans "partie" le morceau de la ligne qui commence à "position"
   et s'arrête au prochain ':'.
   Renvoie la position où commence le morceau suivant. */
int extrairePartie(char ligne[], int position, char partie[], int taille)
{
    int i = 0;    /* position dans "partie" */

    while (ligne[position] != '\0' && ligne[position] != ':') {
        if (i < taille - 1) {       /* pour ne pas déborder */
            partie[i] = ligne[position];
            i++;
        }
        position++;
    }
    partie[i] = '\0';
    nettoyer(partie);               /* enlève les espaces autour des ':' */

    if (ligne[position] == ':') {
        position++;                 /* on saute le ':' */
    }
    return position;
}

/* Lit dict.txt, range les mots et renvoie le dictionnaire rempli */
Dictionnaire charger(Dictionnaire d)
{
    FILE *fichier;
    char ligne[TAILLE_LIGNE];
    Mot m;
    int position;

    fichier = fopen("dict.txt", "r");    /* "r" = lecture */
    if (fichier == NULL) {
        printf("dict.txt introuvable : le dictionnaire est vide.\n");
        return d;
    }

    /* une ligne du fichier = un mot */
    while (lireLigne(fichier, ligne, TAILLE_LIGNE)) {
        position = extrairePartie(ligne, 0, m.francais, TAILLE_MOT);
        position = extrairePartie(ligne, position, m.definition, TAILLE_DEF);
        extrairePartie(ligne, position, m.anglais, TAILLE_MOT);

        /* on garde la ligne seulement si les 3 morceaux existent */
        if (m.francais[0] != '\0' && m.definition[0] != '\0' && m.anglais[0] != '\0') {
            d = ajouterDansTableau(d, m);
        } else if (ligne[0] != '\0') {
            printf("Ligne incorrecte (elle sera effacee) : %s\n", ligne);
        }
    }

    fclose(fichier);
    return d;
}

/* Réécrit tout le fichier avec le contenu du tableau */
void sauvegarder(Dictionnaire d)
{
    FILE *fichier;
    int i;

    fichier = fopen("dict.txt", "w");    /* "w" = écriture */
    if (fichier == NULL) {
        printf("Erreur : impossible d'ecrire dans dict.txt\n");
        return;
    }

    for (i = 0; i < d.taille; i++) {
        fprintf(fichier, "%s : %s : %s\n", d.mots[i].francais,
                d.mots[i].definition, d.mots[i].anglais);
    }
    fclose(fichier);
}


/* ================= Les options du menu ================= */

/* Choix 1 : affiche tous les mots */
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

/* Choix 2 : ajoute un mot et renvoie le dictionnaire modifié */
Dictionnaire ajouterMot(Dictionnaire d)
{
    Mot m;

    saisirTexte("Mot en francais : ", m.francais, TAILLE_MOT);
    saisirTexte("Definition : ", m.definition, TAILLE_DEF);
    saisirTexte("Traduction en anglais : ", m.anglais, TAILLE_MOT);

    /* si la saisie a été interrompue, on n'ajoute rien */
    if (m.francais[0] == '\0' || m.definition[0] == '\0' || m.anglais[0] == '\0') {
        return d;
    }

    d = ajouterDansTableau(d, m);
    sauvegarder(d);    /* on met le fichier à jour */
    printf("Mot ajoute.\n");
    return d;
}

/* Demande un mot et renvoie sa case dans le tableau (-1 si absent) */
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

/* Choix 3 : supprime un mot et renvoie le dictionnaire modifié */
Dictionnaire supprimerMot(Dictionnaire d)
{
    int i = demanderMot(d);
    int j;

    if (i != -1) {
        /* chaque mot suivant recule d'une case */
        for (j = i; j < d.taille - 1; j++) {
            d.mots[j] = d.mots[j + 1];
        }
        d.taille--;       /* un mot de moins */
        sauvegarder(d);    /* on met le fichier à jour */
        printf("Mot supprime.\n");
    }
    return d;
}

/* Choix 4 : affiche la définition d'un mot */
void afficherDefinition(Dictionnaire d)
{
    int i = demanderMot(d);

    if (i != -1) {
        printf("Definition : %s\n", d.mots[i].definition);
    }
}

/* Choix 5 : affiche la traduction d'un mot */
void afficherTraduction(Dictionnaire d)
{
    int i = demanderMot(d);

    if (i != -1) {
        printf("Traduction : %s\n", d.mots[i].anglais);
    }
}

/* Affiche la liste des choix */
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
    int choix = 0;

    /* on réserve 5 cases pour commencer */
    dico.taille = 0;
    dico.capacite = 5;
    dico.mots = malloc(dico.capacite * sizeof(Mot));
    if (dico.mots == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return 1;
    }

    /* on lit le fichier */
    dico = charger(dico);

    /* on répète le menu jusqu'au choix 6 */
    while (choix != 6) {
        afficherMenu();

        if (lireLigne(stdin, saisie, TAILLE_MOT)) {
            choix = atoi(saisie);    /* transforme le texte "3" en nombre 3 */
        } else {
            choix = 6;               /* plus rien à lire : on quitte */
        }

        if (choix == 1) {
            afficherDictionnaire(dico);
        } else if (choix == 2) {
            dico = ajouterMot(dico);
        } else if (choix == 3) {
            dico = supprimerMot(dico);
        } else if (choix == 4) {
            afficherDefinition(dico);
        } else if (choix == 5) {
            afficherTraduction(dico);
        } else if (choix == 6) {
            sauvegarder(dico);
            printf("Au revoir !\n");
        } else {
            printf("Choix invalide.\n");
        }
    }

    free(dico.mots);    /* on libère la mémoire */
    return 0;
}
