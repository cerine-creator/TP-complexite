/*
 * TP N4 : Les TRI  (Algorithmique avancee et complexite)
 *
 * Ce programme ordonne un meme tableau avec chacun des 6 algorithmes :
 *   1. Tri par bulles            (triBulle)
 *      Tri par bulles optimise   (triBulleOpt)
 *   2. Tri gnome                 (triGnome)
 *   3. Tri par distribution      (cle, triAux, triBase)
 *   4. Tri rapide                (partitionner, triRapide)
 *   5. Tri par tas               (inserer, supprimerMin, triTas)
 * et affiche le tableau AVANT et APRES chaque tri.
 *
 * Compilation :  gcc -Wall -Wextra -o main main.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ======================================================================
 * OUTILS
 * ====================================================================== */
static void swap(int *a, int *b){
    int t = *a;
    *a = *b;
    *b = t;
}

/* ======================================================================
 * 1. TRI A BULLES
 * ====================================================================== */
void triBulle(int T[], int n){
    int chg = 1;                              /* Changement = vrai             */
    while(chg){                               /* Tant que Changement = vrai    */
        chg = 0;                              /* Changement <- faux            */
        for(int i = 0; i < n - 1; i++){       /* i de 1 a n-1 (en C : 0..n-2)  */
            if(T[i] > T[i+1]){
                swap(&T[i], &T[i+1]);         /* Permuter                      */
                chg = 1;                      /* Changement <- vrai            */
            }
        }
    }
}

/* Apres le i-eme parcours, les i derniers elements sont a leur place :
 * chaque parcours s'arrete donc un indice avant le precedent. */
void triBulleOpt(int T[], int n){
    int m = n - 1;
    int chg = 1;
    while(chg){
        chg = 0;
        for(int i = 0; i < m; i++){           /* jusqu'a m et non n-1          */
            if(T[i] > T[i+1]){
                swap(&T[i], &T[i+1]);
                chg = 1;
            }
        }
        m--;
    }
}

/* ======================================================================
 * 2. TRI GNOME
 * ====================================================================== */
void triGnome(int T[], int n){
    int i = 0;                                /* on commence au debut          */
    while(i < n - 1){                         /* on s'arrete a la fin          */
        if(T[i] <= T[i+1]){                   /* dans l'ordre : on avance      */
            i++;
        } else {
            swap(&T[i], &T[i+1]);             /* sinon on permute              */
            if(i > 0) i--;                    /* et on recule d'un cran        */
            else      i++;                    /* sauf au debut : on avance     */
        }
    }
}

/* ======================================================================
 * 3. TRI PAR DISTRIBUTION (tri par base)
 * ====================================================================== */

/* Chiffre numero i de x : cle(143,0)=3  cle(143,1)=4  cle(143,2)=1 */
int cle(int x, int i){
    while(i > 0){
        x = x / 10;                           /* on enleve un chiffre a droite */
        i--;
    }
    return x % 10;
}

/* Trie T selon le chiffre numero i (tri stable, en temps lineaire) */
void triAux(int T[], int n, int i){
    int *sortie = malloc((size_t)n * sizeof(int));
    int C[10] = {0};

    for(int j = 0; j < n; j++)                /* 1. compter chaque chiffre     */
        C[cle(T[j], i)]++;

    for(int d = 1; d < 10; d++)               /* 2. cumuler                    */
        C[d] += C[d-1];

    for(int j = n - 1; j >= 0; j--)           /* 3. placer (de droite a gauche) */
        sortie[--C[cle(T[j], i)]] = T[j];

    for(int j = 0; j < n; j++)                /* 4. recopier dans T            */
        T[j] = sortie[j];

    free(sortie);
}

/* Tri par base : un passage par chiffre, des unites vers les chiffres forts */
void triBase(int T[], int n, int k){
    for(int i = 0; i < k; i++)
        triAux(T, n, i);
}

/* Calcule k = nombre de chiffres du plus grand element du tableau */
int calculerK(const int T[], int n){
    int max = 0;
    for(int i = 0; i < n; i++){
        if(T[i] > max) max = T[i];
    }
    if(max == 0) return 1;

    int k = 0;
    while(max > 0){
        max /= 10;
        k++;
    }
    return k;
}

/* ======================================================================
 * 4. TRI RAPIDE  (pivot = premier element du sous-tableau)
 * ====================================================================== */
int partitionner(int tab[], int d, int f){
    int pivot = tab[d];
    int i = d - 1;
    int j = f + 1;
    while(1){
        do { j--; } while(tab[j] > pivot);    /* j recule jusqu'a tab[j] <= pivot */
        do { i++; } while(tab[i] < pivot);    /* i avance jusqu'a tab[i] >= pivot */
        if(i < j) swap(&tab[i], &tab[j]);
        else      return j;
    }
}

void triRapide(int tab[], int p, int r){
    if(p < r){
        int q = partitionner(tab, p, r);      /* Diviser                       */
        triRapide(tab, p, q);                 /* Regner : partie gauche        */
        triRapide(tab, q + 1, r);             /* Regner : partie droite        */
    }                                         /* Combiner : rien a faire       */
}

/* ======================================================================
 * 5. TRI PAR TAS  (tas-min dans un tableau indexe a partir de 1)
 *    pere = i/2     fils gauche = 2i     fils droit = 2i+1
 * ====================================================================== */
void inserer(int tas[], int *taille, int x){
    (*taille)++;
    int i = *taille;
    tas[i] = x;                               /* on ajoute a la fin            */
    while(i > 1 && tas[i/2] > tas[i]){        /* pere plus grand : on remonte  */
        swap(&tas[i/2], &tas[i]);
        i = i / 2;
    }
}

int supprimerMin(int tas[], int *taille){
    int min = tas[1];                         /* le minimum est a la racine    */
    tas[1] = tas[*taille];                    /* le dernier devient la racine  */
    (*taille)--;

    int i = 1;
    while(1){                                 /* on le fait descendre          */
        int g = 2 * i, d = 2 * i + 1, m = i;
        if(g <= *taille && tas[g] < tas[m]) m = g;
        if(d <= *taille && tas[d] < tas[m]) m = d;
        if(m == i) break;                     /* il est a sa place             */
        swap(&tas[i], &tas[m]);
        i = m;
    }
    return min;
}

void triTas(int T[], int n){
    int *tas = malloc((size_t)(n + 1) * sizeof(int));   /* la case 0 est inutilisee */
    int taille = 0;

    for(int k = 0; k < n; k++)                /* construire le tas             */
        inserer(tas, &taille, T[k]);
    for(int k = 0; k < n; k++)                /* retirer le minimum n fois     */
        T[k] = supprimerMin(tas, &taille);

    free(tas);
}

/* ======================================================================
 * AFFICHAGE ET PROGRAMME PRINCIPAL
 * ====================================================================== */
static void afficher(const char *titre, const int T[], int n){
    printf("  %s : ", titre);
    for(int i = 0; i < n; i++) printf("%d ", T[i]);
    printf("\n");
}

static int estTrie(const int T[], int n){
    for(int i = 0; i < n - 1; i++)
        if(T[i] > T[i+1]) return 0;
    return 1;
}
//gcc -O2 -Wall -Wextra main/main.c -o main/tp4.exe
//.\main\tp4.exe

int main(void){
    const char *noms[] = {
        "Tri par bulles",
        "Tri par bulles optimise",
        "Tri gnome",
        "Tri par distribution",
        "Tri rapide",
        "Tri par tas"
    };

    /* Le tableau a trier */
    const int original[] = {124906, 335003, 526925, 997554, 536685, 678636, 9017};
    const int n = (int)(sizeof(original) / sizeof(original[0]));

    int *T = malloc((size_t)n * sizeof(int));
    if(!T){
        printf("Erreur : memoire insuffisante.\n");
        return 1;
    }

    printf("Tableau initial :");
    for(int i = 0; i < n; i++) printf(" %d", original[i]);
    printf("\n\n");

    for(int a = 0; a < 6; a++){
        memcpy(T, original, (size_t)n * sizeof(int));     /* memes donnees pour chaque tri */

        printf("=== %s ===\n", noms[a]);
        afficher("Avant", T, n);

        if(a == 0)      triBulle(T, n);
        else if(a == 1) triBulleOpt(T, n);
        else if(a == 2) triGnome(T, n);
        else if(a == 3) triBase(T, n, calculerK(T, n));
        else if(a == 4) triRapide(T, 0, n - 1);
        else if(a == 5) triTas(T, n);

        afficher("Apres", T, n);
        printf("  %s\n\n", estTrie(T, n) ? "Resultat : tableau trie (OK)"
                                          : "Resultat : ERREUR, tableau non trie");
    }

    free(T);
    return 0;
}