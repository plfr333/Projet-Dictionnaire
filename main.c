#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FICHIER "dict.txt"

typedef struct {
    char mot[MAX];
    char def[300];
    char trad[MAX];
} Mot;

typedef struct {
    Mot *tab;
    int nb;
    int cap;
} Dico;

void sauvegarder(Dico *d);

/* enleve les espaces au debut et a la fin, renvoie le debut de la chaine */
char *nettoyer(char *s)
{
    int n;

    while (*s == ' ')
        s++;
    n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
    return s;
}

/* lit une saisie au clavier, renvoie 0 si on tape r */
int saisir(char *s, int taille)
{
    char tmp[300];
    char *p;
    int c;

    while (1) {
        if (fgets(tmp, sizeof(tmp), stdin) == NULL)
            return 0;
        if (strchr(tmp, '\n') == NULL) {
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }
        p = nettoyer(tmp);

        if (strcmp(p, "r") == 0 || strcmp(p, "R") == 0)
            return 0;
        if (p[0] == '\0')
            printf("Champ vide, recommence : ");
        else if (strchr(p, ':') != NULL)
            printf("Pas de ':' dans le texte, recommence : ");
        else {
            strncpy(s, p, taille - 1);
            s[taille - 1] = '\0';
            return 1;
        }
    }
}

void attendre(void)
{
    char c[20];

    do {
        printf("\nr pour revenir au menu : ");
        if (fgets(c, sizeof(c), stdin) == NULL)
            return;
    } while (c[0] != 'r' && c[0] != 'R');
}

int agrandir(Dico *d)
{
    Mot *nouveau = realloc(d->tab, d->cap * 2 * sizeof(Mot));

    if (nouveau == NULL) {
        printf("Erreur memoire\n");
        return 0;
    }
    d->tab = nouveau;
    d->cap = d->cap * 2;
    return 1;
}

void charger(Dico *d)
{
    FILE *f = fopen(FICHIER, "r");
    char ligne[800];
    char *p1, *p2, *p3;
    Mot m;

    if (f == NULL) {
        printf("%s introuvable, on part d'un dictionnaire vide.\n", FICHIER);
        return;
    }
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        p1 = strtok(ligne, ":");
        p2 = strtok(NULL, ":");
        p3 = strtok(NULL, "\n");
        if (p1 == NULL || p2 == NULL || p3 == NULL)
            continue;   /* ligne pas au bon format */

        strncpy(m.mot, nettoyer(p1), MAX - 1);
        m.mot[MAX - 1] = '\0';
        strncpy(m.def, nettoyer(p2), 299);
        m.def[299] = '\0';
        strncpy(m.trad, nettoyer(p3), MAX - 1);
        m.trad[MAX - 1] = '\0';

        if (d->nb == d->cap && !agrandir(d))
            break;
        d->tab[d->nb] = m;
        d->nb++;
    }
    fclose(f);
    printf("%d mot(s) charge(s)\n", d->nb);
}

void sauvegarder(Dico *d)
{
    int i;
    FILE *f = fopen(FICHIER, "w");

    if (f == NULL) {
        printf("Impossible d'ecrire dans %s\n", FICHIER);
        return;
    }
    for (i = 0; i < d->nb; i++)
        fprintf(f, "%s : %s : %s\n", d->tab[i].mot, d->tab[i].def, d->tab[i].trad);
    fclose(f);
}

void afficher(Dico *d)
{
    int i;

    printf("\n--- Dictionnaire ---\n");
    if (d->nb == 0)
        printf("Vide pour l'instant.\n");
    for (i = 0; i < d->nb; i++)
        printf("%d. %s : %s : %s\n", i + 1, d->tab[i].mot, d->tab[i].def, d->tab[i].trad);
    attendre();
}

void ajouter(Dico *d)
{
    Mot m;

    printf("\n--- Ajouter un mot ---\n");
    while (1) {
        if (d->nb == d->cap && !agrandir(d))
            break;
        printf("\nMot (r pour retour) : ");
        if (!saisir(m.mot, MAX))
            break;
        printf("Definition : ");
        if (!saisir(m.def, 300))
            break;
        printf("Traduction : ");
        if (!saisir(m.trad, MAX))
            break;

        d->tab[d->nb] = m;
        d->nb++;
        sauvegarder(d);
        printf("Mot ajoute !\n");
    }
}

void supprimer(Dico *d)
{
    char mot[MAX];
    int i, j;

    printf("\n--- Supprimer un mot ---\n");
    while (d->nb > 0) {
        printf("\nMot a supprimer (r pour retour) : ");
        if (!saisir(mot, MAX))
            return;

        for (i = 0; i < d->nb; i++) {
            if (strcmp(d->tab[i].mot, mot) == 0)
                break;
        }
        if (i == d->nb) {
            printf("%s n'existe pas.\n", mot);
        } else {
            for (j = i; j < d->nb - 1; j++)
                d->tab[j] = d->tab[j + 1];
            d->nb--;
            sauvegarder(d);
            printf("Mot supprime.\n");
        }
    }
    printf("Le dictionnaire est vide.\n");
}

void definition(void)
{
    printf("\n--- Definition ---\n");
    printf("pas encore fait\n");
    attendre();
}

void traduction(void)
{
    printf("\n--- Traduction ---\n");
    printf("pas encore fait\n");
    attendre();
}

void menu(void)
{
    printf("\n===== DICTIONNAIRE FR / EN =====\n");
    printf("1. Afficher le dictionnaire\n");
    printf("2. Ajouter un mot\n");
    printf("3. Supprimer un mot\n");
    printf("4. Definition d'un mot\n");
    printf("5. Traduction d'un mot\n");
    printf("6. Sauvegarder et quitter\n");
    printf("Choix : ");
}

int main(void)
{
    Dico d;
    char ligne[20];
    int choix;

    d.nb = 0;
    d.cap = 10;
    d.tab = malloc(d.cap * sizeof(Mot));
    if (d.tab == NULL) {
        printf("Erreur memoire\n");
        return 1;
    }
    charger(&d);

    do {
        menu();
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            choix = 6;
        else
            choix = atoi(ligne);

        switch (choix) {
            case 1: afficher(&d);   break;
            case 2: ajouter(&d);    break;
            case 3: supprimer(&d);  break;
            case 4: definition();   break;
            case 5: traduction();   break;
            case 6:
                sauvegarder(&d);
                printf("Sauvegarde dans %s, a bientot !\n", FICHIER);
                break;
            default:
                printf("Choix invalide (1 a 6)\n");
        }
    } while (choix != 6);

    free(d.tab);
    return 0;
}
