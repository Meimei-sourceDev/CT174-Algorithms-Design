#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100
#define INF  1000000

typedef struct {
    int w, v, b, x;      // w: weight, v: value, b: limit, x: chosen quantity
    int id;              // original position (for stable sort)
    double r;            // ratio v / w
    char name[30];
} Item;

Item a[MAXN + 2];        // 1..n, a[n+1] is a sentinel with r = 0

/* mode: 1 = 0-1, 2 = Bounded, 3 = Unbounded
   File: line 1 = m. Next lines: "w v name"  (mode 2: "w v b name") */
int readFile(const char *fn, int mode, int *n, int *m) {
    FILE *f = fopen(fn, "r");
    if (!f) return 0;
    char line[200];
    if (!fgets(line, sizeof line, f)) { fclose(f); return 0; }
    sscanf(line, "%d", m);

    *n = 0;
    while (fgets(line, sizeof line, f) && *n < MAXN) {
        Item *p = &a[*n + 1];
        int pos = 0, c = 0;
        if (sscanf(line, "%d %d %n", &p->w, &p->v, &pos) < 2) continue;

        if (mode == 1)      p->b = 1;
        else if (mode == 3) p->b = INF;
        else {
            if (sscanf(line + pos, "%d %n", &p->b, &c) < 1) continue;
            pos += c;
        }

        strncpy(p->name, line + pos, sizeof p->name - 1);
        p->name[sizeof p->name - 1] = '\0';
        p->name[strcspn(p->name, "\r\n")] = '\0';

        p->x  = 0;
        p->id = *n + 1;
        p->r  = (double)p->v / p->w;
        (*n)++;
    }
    fclose(f);
    return 1;
}

/* STEP 1: sort by ratio v/w, descending (integer compare, no float error) */
int cmpRatio(const void *p, const void *q) {
    const Item *x = p, *y = q;
    long d = (long)y->v * x->w - (long)x->v * y->w;
    if (d) return d > 0 ? 1 : -1;
    return x->id - y->id;
}

/* STEP 2: branch and bound */
int best = 0;                    // best value so far
int cur[MAXN + 2];               // current partial solution

void saveBest(int n, int val) {
    best = val;
    for (int i = 1; i <= n; i++) a[i].x = cur[i];
}

void branchBound(int i, int cap, int val, int n) {
    if (val > best) saveBest(n, val);    // items i..n = 0 is already a valid solution
    if (i > n || cap == 0) return;

    int kmax = cap / a[i].w;
    if (kmax > a[i].b) kmax = a[i].b;    // same kmax rule as the DP version

    for (int k = kmax; k >= 0; k--) {
        int nv = val + k * a[i].v;
        int nc = cap - k * a[i].w;
        int ub = (int)(nv + nc * a[i + 1].r + 1e-9);   // upper bound
        if (ub <= best) break;           // smaller k only gives smaller ub
        cur[i] = k;
        branchBound(i + 1, nc, nv, n);
    }
    cur[i] = 0;
}

void printResult(int n, int m, int mode, const char *title) {
    int tw = 0, tv = 0;
    printf("Phuong an Cai balo - %s (Nhanh can):\n", title);
    printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
    printf("|%-3s|%-21s|%-11s|%-7s|%-7s|%-9s|%-9s|\n",
           "STT", "Ten do vat", "Trong luong", "Gia tri", "Don gia", "So luong", "Phuong an");
    printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
    for (int i = 1; i <= n; i++) {
        char lim[12];
        if (mode == 3) strcpy(lim, "No limit");
        else           sprintf(lim, "%d", a[i].b);
        printf("| %-2d| %-20s|%11d|%7d|%7.2f|%9s|%9d|\n",
               i, a[i].name, a[i].w, a[i].v, a[i].r, lim, a[i].x);
        tw += a[i].w * a[i].x;
        tv += a[i].v * a[i].x;
    }
    printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
    printf("Phuong an (theo thu tu don gia giam dan): X(");
    for (int i = 1; i <= n; i++) printf("%d%s", a[i].x, i < n ? "," : ")");
    printf("\nTrong luong cua ba lo = %5d\n", m);
    printf("Tong trong luong      = %5d\n", tw);
    printf("Tong gia tri          = %5d\n", tv);
}

int main() {
    const char *title[] = {"", "0-1", "Bounded", "Unbounded"};
    int mode, n, m;

    printf("Chon dang (1: 0-1, 2: Bounded, 3: Unbounded): ");
    scanf("%d", &mode);

    if (!readFile("CaiBalo3.txt", mode, &n, &m)) { printf("Khong mo duoc file!\n"); return 1; }

    qsort(&a[1], n, sizeof(Item), cmpRatio);
    a[n + 1].r = 0;                      // sentinel: nothing left after item n

    branchBound(1, m, 0, n);
    printResult(n, m, mode, title[mode]);
    return 0;
}