/*
 * TP N4 : Les TRI  (Algorithmique avancee et complexite)
 *
 * Algorithmes :
 *   1. Tri par bulles            (triBulle)
 *      Tri par bulles optimise   (triBulleOpt)
 *   2. Tri gnome                 (triGnome)
 *   3. Tri par distribution      (cle, triAux, triBase, calculerK)
 *   4. Tri rapide                (partitionner, triRapide)
 *   5. Tri par tas               (inserer, supprimerMin, triTas)
 *
 * Entrees  : lit les fichiers de TP4/data/ ou TP4/datasets/ (generes par script.py)
 * Sorties  : enregistre les resultats separes dans TP4/results/
 *            (un CSV par algorithme avec le nom du fichier data et le nom de l'algo)
 *
 * Compilation : gcc -O2 -Wall -Wextra main/main.c -o main/tp4.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NB_TAILLES 13
#define NB_ORDRES  3
#define NB_REPS_PETITS 10   /* 10 repetitions pour une moyenne fiable (n <= 8e5) */

/* Les 13 tailles exactes de script.py.
 * On utilise "long long" pour n et les indices car 2048e6 * 2 depasse la limite d'un int.
 * Les valeurs du tableau restent en "int" (max 2 047 999 999 < INT_MAX) pour economiser la RAM. */
typedef struct {
    const char *label;
    long long n;
} TailleConfig;

static const TailleConfig TAILLES[NB_TAILLES] = {
    {"1e3",    1000LL},
    {"5e4",    50000LL},
    {"1e5",    100000LL},
    {"2e5",    200000LL},
    {"4e5",    400000LL},
    {"8e5",    800000LL},
    {"32e6",   32000000LL},
    {"64e6",   64000000LL},
    {"128e6",  128000000LL},
    {"256e6",  256000000LL},
    {"512e6",  512000000LL},
    {"1024e6", 1024000000LL},
    {"2048e6", 2048000000LL}
};

static const char *ORDRES[NB_ORDRES] = {"croissant", "decroissant", "aleatoire"};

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
void triBulle(int T[], long long n){
    int chg = 1;
    while(chg){                               /* Tant que Changement = vrai */
        chg = 0;                              /* Changement <- faux         */
        for(long long i = 0; i < n - 1; i++){
            if(T[i] > T[i+1]){
                swap(&T[i], &T[i+1]);
                chg = 1;
            }
        }
    }
}

/* Apres le i-eme parcours, les i derniers elements sont deja a leur place */
void triBulleOpt(int T[], long long n){
    long long m = n - 1;
    int chg = 1;
    while(chg){
        chg = 0;
        for(long long i = 0; i < m; i++){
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
void triGnome(int T[], long long n){
    long long i = 0;
    while(i < n - 1){
        if(T[i] <= T[i+1]){
            i++;                              /* dans l'ordre : on avance   */
        } else {
            swap(&T[i], &T[i+1]);
            if(i > 0) i--;                    /* on recule d'un cran        */
            else      i++;                    /* au debut : on avance       */
        }
    }
}

/* ======================================================================
 * 3. TRI PAR DISTRIBUTION (tri par base)
 * ====================================================================== */

/* Chiffre numero i de x : cle(143,0)=3  cle(143,1)=4  cle(143,2)=1 */
int cle(int x, int i){
    while(i > 0){
        x = x / 10;
        i--;
    }
    return x % 10;
}

/* Calcule k = nombre de chiffres du plus grand element du tableau */
int calculerK(const int T[], long long n){
    int max = 0;
    for(long long i = 0; i < n; i++){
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

/* Trie T selon le chiffre numero i (tri stable, en temps lineaire O(n)) */
void triAux(int T[], long long n, int i){
    if(n <= 1) return;

    int *sortie = malloc((size_t)n * sizeof(int));
    if(!sortie){
        printf("Erreur : RAM insuffisante dans triAux (n = %lld).\n", n);
        return;
    }

    long long C[10] = {0};

    for(long long j = 0; j < n; j++)          /* 1. compter chaque chiffre     */
        C[cle(T[j], i)]++;

    for(int d = 1; d < 10; d++)               /* 2. cumuler les positions      */
        C[d] += C[d-1];

    for(long long j = n - 1; j >= 0; j--)     /* 3. placer de droite a gauche  */
        sortie[--C[cle(T[j], i)]] = T[j];

    for(long long j = 0; j < n; j++)          /* 4. recopier dans T            */
        T[j] = sortie[j];

    free(sortie);
}

/* Un passage par chiffre, des unites (0) vers les chiffres forts (k - 1) */
void triBase(int T[], long long n, int k){
    for(int i = 0; i < k; i++)
        triAux(T, n, i);
}

/* ======================================================================
 * 4. TRI RAPIDE  (pivot = premier element du sous-tableau)
 * ====================================================================== */
long long partitionner(int tab[], long long d, long long f){
    int pivot = tab[d];
    long long i = d - 1;
    long long j = f + 1;
    while(1){
        do { j--; } while(tab[j] > pivot);    /* j recule jusqu'a tab[j] <= pivot */
        do { i++; } while(tab[i] < pivot);    /* i avance jusqu'a tab[i] >= pivot */
        if(i < j) swap(&tab[i], &tab[j]);
        else      return j;
    }
}

/* On fait l'appel recursif uniquement sur la plus petite moitie et on boucle sur
 * l'autre : cela garde le meme algorithme sans jamais faire debordement de pile
 * sur les grands tableaux "croissant" et "decroissant". */
void triRapide(int tab[], long long p, long long r){
    while(p < r){
        long long q = partitionner(tab, p, r);
        if(q - p < r - (q + 1)){
            triRapide(tab, p, q);
            p = q + 1;
        } else {
            triRapide(tab, q + 1, r);
            r = q;
        }
    }
}

/* ======================================================================
 * 5. TRI PAR TAS  (tas-min dans un tableau indexe a partir de 1)
 *    pere = i/2     fils gauche = 2i     fils droit = 2i+1
 * ====================================================================== */
void inserer(int tas[], long long *taille, int x){
    (*taille)++;
    long long i = *taille;
    tas[i] = x;

    /* Tant qu'on n'est pas a la racine et que le pere est plus grand, on remonte */
    while(i > 1 && tas[i/2] > tas[i]){
        swap(&tas[i/2], &tas[i]);
        i = i / 2;
    }
}

int supprimerMin(int tas[], long long *taille){
    int min = tas[1];
    tas[1] = tas[*taille];
    (*taille)--;

    /* On fait redescendre la racine vers le plus petit de ses fils */
    long long i = 1;
    while(1){
        long long g = 2 * i;
        long long d = 2 * i + 1;
        long long m = i;

        if(g <= *taille && tas[g] < tas[m]) m = g;
        if(d <= *taille && tas[d] < tas[m]) m = d;
        if(m == i) break;

        swap(&tas[i], &tas[m]);
        i = m;
    }
    return min;
}

void triTas(int T[], long long n){
    if(n <= 0) return;

    int *tas = malloc((size_t)(n + 1) * sizeof(int));
    if(!tas){
        printf("Erreur : RAM insuffisante dans triTas (n = %lld).\n", n);
        return;
    }
    long long taille = 0;

    /* Etape 1 : construire le tas-min */
    for(long long k = 0; k < n; k++)
        inserer(tas, &taille, T[k]);

    /* Etape 2 : extraire le minimum n fois */
    for(long long k = 0; k < n; k++)
        T[k] = supprimerMin(tas, &taille);

    free(tas);
}

/* ======================================================================
 * ENTREES / SORTIES (TP4/data ou TP4/datasets -> TP4/results)
 * ====================================================================== */
static char dossierBase[64] = "";

static const char *NOMS_ALGOS[6] = {
    "Tri par bulles",
    "Tri par bulles optimise",
    "Tri gnome",
    "Tri par distribution",
    "Tri rapide",
    "Tri par tas"
};

static const char *SLUGS_ALGOS[6] = {
    "bulle", "bulle_opt", "gnome", "distribution", "rapide", "tas"
};

/* Lance l'algorithme numero algo (0 a 5) sur T */
static void executerAlgo(int algo, int T[], long long n){
    if(algo == 0)      triBulle(T, n);
    else if(algo == 1) triBulleOpt(T, n);
    else if(algo == 2) triGnome(T, n);
    else if(algo == 3) triBase(T, n, calculerK(T, n));
    else if(algo == 4) triRapide(T, 0, n - 1);
    else if(algo == 5) triTas(T, n);
}

static int estTrie(const int T[], long long n){
    for(long long i = 0; i < n - 1; i++)
        if(T[i] > T[i+1]) return 0;
    return 1;
}

static void afficher(const char *titre, const int T[], long long n, long long maxAff){
    printf("  %s : ", titre);
    long long limite = (n < maxAff) ? n : maxAff;
    for(long long i = 0; i < limite; i++) printf("%d ", T[i]);
    if(n > maxAff) printf("...");
    printf("\n");
}

/* Determine ou se trouve le dossier TP4 selon l'endroit d'ou l'exe est lance */
static void detecterDossierBase(void){
    const char *bases[] = {"", "../", "TP4/"};
    char testChemin[128];
    for(int b = 0; b < 3; b++){
        snprintf(testChemin, sizeof(testChemin), "%sresults/test_write.tmp", bases[b]);
        FILE *f = fopen(testChemin, "w");
        if(f){
            fclose(f);
            remove(testChemin);
            strcpy(dossierBase, bases[b]);
            return;
        }
    }
}

/* Lit un fichier simple dans TP4/data/<nomFichier> (avec ou sans n en 1ere ligne) */
static int *lireFichierData(const char *nomFichier, long long *nOut){
    const char *bases[] = {"", "../", "TP4/"};
    FILE *f = NULL;
    char chemin[256];

    for(int b = 0; b < 3; b++){
        snprintf(chemin, sizeof(chemin), "%sdata/%s", bases[b], nomFichier);
        f = fopen(chemin, "r");
        if(f){
            strcpy(dossierBase, bases[b]);
            break;
        }
    }
    if(!f){
        printf("Erreur : impossible d'ouvrir data/%s\n", nomFichier);
        return NULL;
    }
    printf("Fichier lu : %s\n", chemin);

    long long total = 0, premier = 0;
    int val = 0;
    while(fscanf(f, "%d", &val) == 1){
        if(total == 0) premier = val;
        total++;
    }
    if(total <= 0){
        fclose(f);
        return NULL;
    }

    rewind(f);
    long long n = total;
    if(premier > 0 && total == premier + 1){
        long long tmp;
        fscanf(f, "%lld", &tmp);
        n = tmp;
    }

    int *T = malloc((size_t)n * sizeof(int));
    if(!T){
        printf("Erreur : RAM insuffisante pour %lld entiers.\n", n);
        fclose(f);
        return NULL;
    }

    for(long long i = 0; i < n; i++){
        if(fscanf(f, "%d", &T[i]) != 1){
            printf("Erreur de lecture dans %s.\n", chemin);
            free(T);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    *nOut = n;
    return T;
}

/* Lit un fichier genere par script.py (cherche dans datasets/ puis data/) */
static int *lireFichierScript(const char *ordre, const char *label, long long n, char *nomDataOut){
    const char *bases[] = {"", "../", "TP4/"};
    const char *racines[] = {"datasets", "data"};
    FILE *f = NULL;
    char chemin[256];

    snprintf(nomDataOut, 128, "%s/array_%s_%lld.txt", ordre, label, n);

    for(int b = 0; b < 3 && !f; b++){
        for(int r = 0; r < 2 && !f; r++){
            snprintf(chemin, sizeof(chemin), "%s%s/%s", bases[b], racines[r], nomDataOut);
            f = fopen(chemin, "r");
            if(f) strcpy(dossierBase, bases[b]);
        }
    }

    if(!f){
        printf("  [ABSENT] %s (non genere par script.py)\n", nomDataOut);
        return NULL;
    }

    int *T = malloc((size_t)n * sizeof(int));
    if(!T){
        printf("  [RAM INSUFFISANTE] %s (%.2f Go necessaires)\n",
               nomDataOut, (double)n * sizeof(int) / (1024.0 * 1024.0 * 1024.0));
        fclose(f);
        return NULL;
    }

    for(long long i = 0; i < n; i++){
        if(fscanf(f, "%d", &T[i]) != 1){
            printf("  [ERREUR LECTURE] %s (indice %lld)\n", nomDataOut, i);
            free(T);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    return T;
}

/* Enregistre un tableau trie dans TP4/results/ avec l'algo et le nom du fichier data */
static void enregistrerTableau(int algo, const char *nomDataPropre, const char *nomDataOriginal,
                               const int T[], long long n, double temps, int ok){
    char chemin[256];
    snprintf(chemin, sizeof(chemin), "%sresults/%s_%s.txt",
             dossierBase, SLUGS_ALGOS[algo], nomDataPropre);

    FILE *f = fopen(chemin, "w");
    if(!f){
        printf("  Attention : impossible d'ecrire %s\n", chemin);
        return;
    }

    fprintf(f, "# Algorithme : %s\n", NOMS_ALGOS[algo]);
    fprintf(f, "# Fichier data : %s\n", nomDataOriginal);
    fprintf(f, "# Taille n : %lld | Temps : %.6f s | Statut : %s\n",
            n, temps, ok ? "OK" : "ERREUR");
    for(long long i = 0; i < n; i++){
        fprintf(f, "%d%c", T[i], (i % 10 == 9 || i == n - 1) ? '\n' : ' ');
    }
    fclose(f);
}

/* ======================================================================
 * MODES D'EXECUTION
 * ====================================================================== */

/* Mode 0 : tester les 6 algorithmes sur un seul fichier de data/ (ex: test.txt) */
static void modeFichierUnique(void){
    char nomFichier[128] = "test.txt";
    printf("Nom du fichier dans data/ (Entree pour test.txt) : ");
    if(fgets(nomFichier, sizeof(nomFichier), stdin) != NULL){
        size_t len = strlen(nomFichier);
        if(len > 0 && nomFichier[len - 1] == '\n') nomFichier[len - 1] = '\0';
        if(nomFichier[0] == '\0') strcpy(nomFichier, "test.txt");
    }

    long long n = 0;
    int *original = lireFichierData(nomFichier, &n);
    if(!original) return;

    int *T = malloc((size_t)n * sizeof(int));
    if(!T){
        printf("Erreur : RAM insuffisante.\n");
        free(original);
        return;
    }

    /* Nettoyer nomFichier pour le nom de sortie (ex: "test.txt" -> "test") */
    char baseNom[128];
    strncpy(baseNom, nomFichier, sizeof(baseNom) - 1);
    baseNom[sizeof(baseNom) - 1] = '\0';
    char *point = strrchr(baseNom, '.');
    if(point) *point = '\0';

    char cheminCsv[256];
    snprintf(cheminCsv, sizeof(cheminCsv), "%sresults/resultats_%s.csv", dossierBase, baseNom);
    FILE *csv = fopen(cheminCsv, "w");
    if(csv) fprintf(csv, "Algorithme;Fichier_Data;n;Temps(s);Statut\n");

    printf("%lld valeurs chargees.\n", n);
    afficher("Tableau initial", original, n, 10);
    printf("\n");

    for(int a = 0; a < 6; a++){
        memcpy(T, original, (size_t)n * sizeof(int));

        clock_t debut = clock();
        executerAlgo(a, T, n);
        double temps = (double)(clock() - debut) / CLOCKS_PER_SEC;

        int ok = estTrie(T, n);
        printf("[%d] %-23s | data = %-12s | Temps = %.4f s | %s\n",
               a + 1, NOMS_ALGOS[a], nomFichier, temps, ok ? "OK" : "ERREUR");
        afficher("  Apres", T, n, 10);

        enregistrerTableau(a, baseNom, nomFichier, T, n, temps, ok);
        if(csv) fprintf(csv, "%s;%s;%lld;%.6f;%s\n",
                        NOMS_ALGOS[a], nomFichier, n, temps, ok ? "OK" : "ERREUR");
    }

    if(csv) fclose(csv);
    printf("\nResultats enregistres separement dans %sresults/\n", dossierBase);
    free(T);
    free(original);
}

/* Execute un algorithme sur toutes les tailles et ordres de script.py */
static void testerAlgoSurScript(int algo, int maxTailles){
    detecterDossierBase();

    char cheminCsv[256];
    snprintf(cheminCsv, sizeof(cheminCsv), "%sresults/resultats_%s.csv",
             dossierBase, SLUGS_ALGOS[algo]);

    FILE *csv = fopen(cheminCsv, "w");
    if(!csv){
        printf("Impossible de creer %s\n", cheminCsv);
        return;
    }
    fprintf(csv, "Algorithme;Fichier_Data;Ordre;Label;n;Temps(s);Statut\n");

    printf("\n================ %s ================\n", NOMS_ALGOS[algo]);

    for(int t = 0; t < maxTailles; t++){
        const char *label = TAILLES[t].label;
        long long n = TAILLES[t].n;
        int reps = (n <= 800000LL) ? NB_REPS_PETITS : 1;

        for(int o = 0; o < NB_ORDRES; o++){
            const char *ordre = ORDRES[o];
            char nomData[128];

            int *original = lireFichierScript(ordre, label, n, nomData);
            if(!original){
                fprintf(csv, "%s;%s;%s;%s;%lld;-1;NON_TESTE\n",
                        NOMS_ALGOS[algo], nomData, ordre, label, n);
                fflush(csv);
                continue;
            }

            double sommeTemps = 0.0;
            int ok = 1;

            if(reps == 1){
                clock_t debut = clock();
                executerAlgo(algo, original, n);
                sommeTemps = (double)(clock() - debut) / CLOCKS_PER_SEC;
                ok = estTrie(original, n);
            } else {
                int *copie = malloc((size_t)n * sizeof(int));
                if(!copie){
                    /* Si pas assez de RAM pour 2 tableaux, on trie une seule fois */
                    clock_t debut = clock();
                    executerAlgo(algo, original, n);
                    sommeTemps = (double)(clock() - debut) / CLOCKS_PER_SEC;
                    ok = estTrie(original, n);
                    reps = 1;
                } else {
                    for(int r = 0; r < reps; r++){
                        memcpy(copie, original, (size_t)n * sizeof(int));
                        clock_t debut = clock();
                        executerAlgo(algo, copie, n);
                        sommeTemps += (double)(clock() - debut) / CLOCKS_PER_SEC;
                        if(r == 0) ok = estTrie(copie, n);
                    }
                    /* Sauvegarde du tableau trie pour les tailles raisonnables (<= 8e5) */
                    char nomPropre[128];
                    snprintf(nomPropre, sizeof(nomPropre), "%s_%s", ordre, label);
                    enregistrerTableau(algo, nomPropre, nomData, copie, n, sommeTemps / reps, ok);
                    free(copie);
                }
            }

            double moyenne = sommeTemps / reps;
            printf("  %-23s | %-30s | n=%-10lld | %.6f s | %s\n",
                   NOMS_ALGOS[algo], nomData, n, moyenne, ok ? "OK" : "ERREUR");
            fprintf(csv, "%s;%s;%s;%s;%lld;%.6f;%s\n",
                    NOMS_ALGOS[algo], nomData, ordre, label, n, moyenne, ok ? "OK" : "ERREUR");
            fflush(csv);

            free(original);
        }
    }

    fclose(csv);
    printf("CSV enregistre dans : %s\n", cheminCsv);
}

static int demanderNbTailles(int defaut){
    int k = defaut;
    char buf[32];
    printf("\nTailles de script.py :\n");
    for(int i = 0; i < NB_TAILLES; i++){
        printf("  %2d -> %-6s (%lld)\n", i + 1, TAILLES[i].label, TAILLES[i].n);
    }
    printf("Jusqu'a quelle taille tester (1 a %d, Entree = %d) : ", NB_TAILLES, defaut);
    if(fgets(buf, sizeof(buf), stdin) != NULL){
        int val = atoi(buf);
        if(val >= 1 && val <= NB_TAILLES) k = val;
    }
    return k;
}

int main(void){
    char buf[32];
    int choix = 0;

    printf("=== TP4 : Les algorithmes de tri ===\n");
    printf("0 = Tester les 6 algos sur 1 fichier de data/ (ex: test.txt)\n");
    printf("1 = Tri par bulles            (fichiers script.py -> results/resultats_bulle.csv)\n");
    printf("2 = Tri par bulles optimise   (fichiers script.py -> results/resultats_bulle_opt.csv)\n");
    printf("3 = Tri gnome                 (fichiers script.py -> results/resultats_gnome.csv)\n");
    printf("4 = Tri par distribution      (fichiers script.py -> results/resultats_distribution.csv)\n");
    printf("5 = Tri rapide                (fichiers script.py -> results/resultats_rapide.csv)\n");
    printf("6 = Tri par tas               (fichiers script.py -> results/resultats_tas.csv)\n");
    printf("7 = Tous les tris lents (1, 2, 3) sur script.py\n");
    printf("8 = Tous les tris rapides (4, 5, 6) sur script.py\n");
    printf("Votre choix : ");

    if(fgets(buf, sizeof(buf), stdin) == NULL) return 1;
    choix = atoi(buf);

    if(choix == 0){
        modeFichierUnique();
    } else if(choix >= 1 && choix <= 6){
        int defaut = (choix <= 3) ? 6 : NB_TAILLES;
        int maxT = demanderNbTailles(defaut);
        testerAlgoSurScript(choix - 1, maxT);
    } else if(choix == 7){
        int maxT = demanderNbTailles(6);
        for(int a = 0; a <= 2; a++) testerAlgoSurScript(a, maxT);
    } else if(choix == 8){
        int maxT = demanderNbTailles(NB_TAILLES);
        for(int a = 3; a <= 5; a++) testerAlgoSurScript(a, maxT);
    } else {
        printf("Choix invalide.\n");
    }

    return 0;
}
