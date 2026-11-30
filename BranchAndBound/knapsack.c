#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100
#define INF 1e9

typedef struct{
    int w,v,b,x,id;
    char name[30];
    double r;
}Item;

Item a[MAXN + 2];

int readFile(const char *fn, int mode, int *n, int *m){
    FILE *f = fopen(fn, "r");
    char line[200];
    if(!f) return 0;
    if(!fgets(line, sizeof line, f)){
        fclose(f);
        return 0;
    }
    sscanf(line, "%d", m);
    *n = 0;
    while(fgets(line, sizeof line, f) && *n < MAXN){
        Item *p = &a[*n + 1];
        int pos = 0, c = 0;
        if(sscanf(line, "%d %d %n", &p->w, &p->v, &pos) < 2) continue;
        if(mode == 1) p->b = INF;
        else if(mode == 3) p->b = 1;
        else{
            if(sscanf(line + pos, "%d %n", &p->b, &c) < 2) continue;
            pos+=c;
        }
        strncpy(p->name, line + pos, sizeof p->name - 1);
        p->name[sizeof p->name - 1] = '\0';
        p->name[strcspn(p->name, "\r\n")] = '\0';
        p->x = 0;
        p->r = (double)p->v/p->w;
        p->id = *n + 1;
        (*n)++;
    }
    fclose(f);
    return 1;
}

int cmpRatio(const void *p, const void *q){
    const Item *x = p, *y = q;
    long d = (long)y->v * x->w - (long)y->w * x->v;
    if(d) return d > 0 ? 1 : -1;
    return x->id - y->id; 
}

int best = 0;
int cur[MAXN + 2];

void saveBest(int n, int val){
    best = val;
    for(int i = 0; i <= n; i++)
        a[i].x = cur[i];
}

void branchBound(int i, int cap, int val, int n){
    if(val > best) saveBest(n, val);
    if(i > n || cap == 0) return;

    int kmax = cap / a[i].w;
    if(kmax > a[i].b) kmax = a[i].b;

    for(int k = kmax; k >= 0; k--){
        int nv = val + k*a[i].v;
        int nc = cap - k*a[i].w;
        int ub = (int) (nv + nc * a[i+1].r + 1e-9);
        if(ub <= best) break;
        cur[i] = k;
        branchBound(i+1, nc, nv, n);
    }
    cur[i] = 0;

}

void printLine(const int w[], int k){
    for(int i = 0; i <= k; i++){
        putchar('|');
        for(int j = 0; j < w[i]; j++)
            putchar('-');
    }
    printf("|\n");
}

void printResult(int mode, int n, int m){
    int tw = 0, tv = 0;
    int w[] = {3, 21, 11, 7, 7, 9, 9};
    printf("Phuong an cai balo:\n");
    printLine(w, 6);
    printf("|%-3s|%-21s|%-11s|%-7s|%-7s|%-9s|%-9s|\n",
        "STT", "Ten do vat", "Trong luong", "Gia tri", "Don gia", "So luong", "Phuong an");
    printLine(w, 6);
    for(int i = 1; i <= n; i++){
        char lim[20];
        if(mode == 1) strcpy(lim, "unlimited");
        else sprintf(lim, "%d", a[i].b);
        printf("| %-2d| %-20s|%11d|%7d|%7.2f|%9s|%9d|\n",
            i, a[i].name, a[i].w, a[i].v, a[i].r, lim, a[i].x);
        tw+=a[i].x * a[i].w;
        tv+=a[i].x * a[i].v;
    }
    printLine(w, 6);
    printf("Phuong an theo thu tu don gia giam dan: X(");
    for(int i = 1; i <= n; i++){
        printf("%d%s", a[i].x, i < n ? "," : ")");
    }
    printf("\n");
    printf("Trong luong cua balo  =%5d\n", m);
    printf("Tong trong luong      =%5d\n", tw);
    printf("Tong gia tri          =%5d\n", tv);
}

int main(){
    int mode = 1, n,m;
    readFile("CaiBalo1.txt", mode, &n, &m);
    qsort(&a[1], n, sizeof(Item), cmpRatio);
    branchBound(1, m, 0, n);
    a[n+1].r = 0;
    printResult(mode, n, m);
    return 0;
}