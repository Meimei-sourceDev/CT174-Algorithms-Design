#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 20
#define INF  1e9

int    n;
double w[MAXN][MAXN];            // w[i][j]: distance between city i and city j
int    tour[MAXN];               // result: cities in visiting order

int readFile(const char *fn) {
    FILE *f = fopen(fn, "r");
    if (!f) return 0;
    if (fscanf(f, "%d", &n) != 1 || n > MAXN) { fclose(f); return 0; }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (fscanf(f, "%lf", &w[i][j]) != 1) { fclose(f); return 0; }
    fclose(f);
    return 1;
}

void printMatrix() {
    printf("Ma tran trong so cua do thi:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf(" %c%c =%5.2f  ", 'a' + i, 'a' + j, w[i][j]);
        printf("\n");
    }
}

void printResult(const char *title) {
    double sum = 0;
    printf("Phuong an tim duoc (%s):\n", title);
    for (int i = 0; i < n; i++) {
        int u = tour[i], v = tour[(i + 1) % n];
        printf("  Canh %c%c = %5.2f\n", 'a' + u, 'a' + v, w[u][v]);
        sum += w[u][v];
    }
    printf("Chu trinh:\n  ");
    for (int i = 0; i < n; i++) printf("%c -> ", 'a' + tour[i]);
    printf("%c\n", 'a' + tour[0]);
    printf("Tong do dai cac canh cua chu trinh = %5.2f\n\n", sum);
}

/* ================= BRANCH AND BOUND ================= */
double best, minEdge;
int    cur[MAXN], bestTour[MAXN], used[MAXN];

/* i = number of cities already placed in cur[0..i-1], cost = length of the path so far */
void branchBound(int i, double cost) {
    int u = cur[i - 1];
    if (i == n) {                                   // all cities placed: close the cycle
        double total = cost + w[u][cur[0]];
        if (total < best) { best = total; memcpy(bestTour, cur, sizeof cur); }
        return;
    }
    for (int v = 0; v < n; v++) {
        if (used[v]) continue;
        double nc = cost + w[u][v];
        double lb = nc + (n - i) * minEdge;         // lower bound: n-i edges still needed
        if (lb >= best) continue;                   // cannot beat the best -> prune
        used[v] = 1; cur[i] = v;
        branchBound(i + 1, nc);
        used[v] = 0;
    }
}

void solveBB(int start) {
    minEdge = INF;                                  // smallest edge, computed ONCE
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && w[i][j] < minEdge) minEdge = w[i][j];
    best = INF;
    memset(used, 0, sizeof used);
    cur[0] = start; used[start] = 1;
    branchBound(1, 0);
    memcpy(tour, bestTour, sizeof tour);
}

/* ================= GREEDY (cheapest edge first) ================= */
typedef struct { double w; int u, v, id; } Edge;

int cmpEdge(const void *p, const void *q) {
    const Edge *x = p, *y = q;
    if (x->w < y->w) return -1;
    if (x->w > y->w) return  1;
    return x->id - y->id;                           // tie: keep the original order
}

int parent[MAXN], deg[MAXN], adj[MAXN][2];

int findRoot(int u) { while (u != parent[u]) u = parent[u]; return u; }

void solveGreedy(int start) {
    Edge e[MAXN * MAXN / 2];
    int m = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            e[m].w = w[i][j]; e[m].u = i; e[m].v = j; e[m].id = m;
            m++;
        }
    qsort(e, m, sizeof(Edge), cmpEdge);

    printf("Cac canh sau khi sap xep:\n");
    for (int i = 0; i < m; i++)
        printf("%3d   %c%c   %5.2f\n", i + 1, 'a' + e[i].u, 'a' + e[i].v, e[i].w);
    printf("\n");

    for (int i = 0; i < n; i++) { parent[i] = i; deg[i] = 0; }

    int k = 0;                                      // number of edges chosen
    for (int i = 0; i < m && k < n; i++) {
        int u = e[i].u, v = e[i].v;
        if (deg[u] == 2 || deg[v] == 2) continue;   // rule 1: degree <= 2
        int ru = findRoot(u), rv = findRoot(v);
        if (ru == rv && k < n - 1) continue;        // rule 2: no cycle, except the LAST edge
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
        parent[rv] = ru;
        k++;
    }

    int prev = -1, c = start;                       // walk along the chosen edges
    for (int i = 0; i < n; i++) {
        tour[i] = c;
        int next = (adj[c][0] != prev) ? adj[c][0] : adj[c][1];
        prev = c; c = next;
    }
}

int main() {
    int  mode;
    char s, again;

    printf("Chon thuat toan (1: Nhanh can, 2: Tham lam): ");
    scanf("%d", &mode);

    if (!readFile("TSP1.txt")) { printf("Khong doc duoc file!\n"); return 1; }

    do {
        printMatrix();
        do {
            printf("Chon thanh pho xuat phat (a,.., %c): ", 'a' + n - 1);
            scanf(" %c", &s);
        } while (s < 'a' || s >= 'a' + n);

        if (mode == 1) { solveBB(s - 'a');     printResult("Nhanh can"); }
        else           { solveGreedy(s - 'a'); printResult("Tham lam");  }

        printf("Tiep tuc (Y/N)? ");
        scanf(" %c", &again);
    } while (again == 'y' || again == 'Y');
    return 0;
}