/* bhek.c (Juan Oliver, 2026) - Busca contraejemplos a la Conjetura 1 de Barrett-Evans-Hall-Kempton
 * (arXiv:2201.04225):
 *   lambda_2(G) >= f_n(k),  k = |D(G)|/2,  D(G) = vertices con excentricidad >= 3,
 *   f_n(x) = ( (n-x+1) - sqrt((n-x+1)^2 - 4(n-2x)) ) / 2
 *
 * Lee grafos en formato graph6 por stdin (p.ej. desde geng -c n).
 * Por defecto solo comprueba diametro 3 y 4 (los demas casos estan demostrados).
 * Opcion -a: comprueba todos los grafos conexos (para validar el programa).
 *
 * Compilar:  gcc -O2 -march=native -o bhek bhek.c -lm
 * Uso:       geng -c 10 -q | ./bhek
 *            geng -c 11 -q 0/64 | ./bhek > sospechosos_0.txt   (trozo 0 de 64)
 *
 * Metodo rapido: lambda_2 > cota + DELTA  <=>  L - (cota+DELTA) I tiene exactamente un
 * autovalor negativo (inercia por eliminacion LDL^T). Solo los grafos que no pasan ese
 * filtro (o con pivote casi nulo) se calculan con Jacobi. DELTA = 1e-6 por defecto
 * (-DDELTA=0.03 al compilar para listar tambien los casi-contraejemplos).
 *
 * Salida por stdout: cada grafo con hueco lambda_2 - cota < TOL_PRINT (sospechoso),
 * en una linea: graph6 n diam |D| lambda2 cota hueco.
 * Resumen final por stderr.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAXN 16
#define TOL_PRINT 1e-9
#ifndef DELTA
#define DELTA 1e-6
#endif
static long long nslow;   /* imprime todo lo que este por debajo de este hueco */

static int n;
static unsigned adj[MAXN];

static int parse_g6(const char *s) {
    if (s[0] < 63 || s[0] > 126) return -1;
    n = s[0] - 63;
    if (n > MAXN) return -1;
    memset(adj, 0, sizeof adj);
    int k = 6, idx = 1, x = 0;
    for (int j = 1; j < n; j++)
        for (int i = 0; i < j; i++) {
            if (k == 6) { x = s[idx++] - 63; k = 0; }
            if (x & (32 >> k)) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
            k++;
        }
    return n;
}

/* excentricidades por BFS con mascaras de bits; devuelve diametro (99 si no conexo) */
static int eccentricities(int *ecc) {
    unsigned all = (n == 32) ? 0xffffffffu : ((1u << n) - 1);
    int diam = 0;
    for (int v = 0; v < n; v++) {
        unsigned seen = 1u << v, front = seen;
        int d = 0;
        while (seen != all) {
            unsigned nf = 0;
            for (unsigned f = front; f; f &= f - 1) nf |= adj[__builtin_ctz(f)];
            nf &= ~seen;
            if (!nf) { ecc[v] = 99; return 99; }
            seen |= nf; front = nf; d++;
        }
        ecc[v] = d;
        if (d > diam) diam = d;
    }
    return diam;
}

/* autovalores de una matriz simetrica por Jacobi ciclico */
static void jacobi(double a[MAXN][MAXN], int m, double *ev) {
    for (int sweep = 0; sweep < 100; sweep++) {
        double off = 0;
        for (int p = 0; p < m; p++) for (int q = p + 1; q < m; q++) off += a[p][q] * a[p][q];
        if (off < 1e-30) break;
        for (int p = 0; p < m; p++)
            for (int q = p + 1; q < m; q++) {
                if (fabs(a[p][q]) < 1e-300) continue;
                double theta = (a[q][q] - a[p][p]) / (2 * a[p][q]);
                double t = (theta >= 0 ? 1 : -1) / (fabs(theta) + sqrt(theta * theta + 1));
                double c = 1 / sqrt(t * t + 1), s = t * c;
                for (int k = 0; k < m; k++) {
                    double akp = a[k][p], akq = a[k][q];
                    a[k][p] = c * akp - s * akq;
                    a[k][q] = s * akp + c * akq;
                }
                for (int k = 0; k < m; k++) {
                    double apk = a[p][k], aqk = a[q][k];
                    a[p][k] = c * apk - s * aqk;
                    a[q][k] = s * apk + c * aqk;
                }
            }
    }
    for (int i = 0; i < m; i++) ev[i] = a[i][i];
}


static int neg_count(double a[MAXN][MAXN], int m, double s, int *ok) {
    double A[MAXN][MAXN]; int neg=0; *ok=1;
    for(int i=0;i<m;i++) for(int j=0;j<m;j++) A[i][j]=a[i][j]-(i==j?s:0);
    for(int k=0;k<m;k++){
        double p=A[k][k];
        if (fabs(p)<1e-10){*ok=0;return -1;}
        if(p<0) neg++;
        for(int i=k+1;i<m;i++){ double f=A[i][k]/p; if(f!=0) for(int j=k+1;j<m;j++) A[i][j]-=f*A[k][j]; }
    }
    return neg;
}
static int cmpd(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}

int main(int argc, char **argv) {
    int all = (argc > 1 && strcmp(argv[1], "-a") == 0);
    char line[256];
    long long total = 0, checked = 0, near = 0, viol = 0;
    double mingap = 1e9; char minline[256] = "";
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0;
        if (parse_g6(line) < 2) continue;
        total++;
        int ecc[MAXN];
        int diam = eccentricities(ecc);
        if (diam == 99) continue;                 /* no conexo: la cota vale 0, trivial */
        if (!all && (diam <= 2 || diam >= 5)) continue;  /* casos demostrados */
        checked++;
        int D = 0;
        for (int v = 0; v < n; v++) if (ecc[v] >= 3) D++;
        double k = D / 2.0, A = n - k + 1;
        double bound = (A - sqrt(A * A - 4 * (n - 2 * k))) / 2;
        double L[MAXN][MAXN], ev[MAXN];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            L[i][j] = (i == j) ? __builtin_popcount(adj[i]) : (((adj[i] >> j) & 1) ? -1 : 0);
        { int ok; int ng = neg_count(L, n, bound + DELTA, &ok);
          if (ok && ng == 1) continue;   /* lambda2 > bound+DELTA: lejos, descartado rapido */
          nslow++; }
        jacobi(L, n, ev);
        qsort(ev, n, sizeof(double), cmpd);
        double gap = ev[1] - bound;
        if (gap < mingap) { mingap = gap; strcpy(minline, line); }
        if (gap < TOL_PRINT) {
            near++;
            if (gap < -1e-7) viol++;
            printf("%s n=%d diam=%d D=%d l2=%.15f cota=%.15f hueco=%.3e\n",
                   line, n, diam, D, ev[1], bound, gap);
        }
    }
    fprintf(stderr, "leidos=%lld comprobados=%lld casi-igualdad(<1e-9)=%lld "
                    "VIOLACIONES(<-1e-7)=%lld hueco_min=%.3e en %s lentos=%lld\n",
            total, checked, near, viol, mingap, minline, nslow);
    return 0;
}
