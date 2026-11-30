#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100
#define INF 1e9

typedef struct{
    int w, v, b, x;
    char id;
    double r;
    char name[30];
}Item;
Item a[MAXN + 1];
int readFile(const char *fn, int mode, int *n, int *m){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    char line[200];
    if(!fgets(line, sizeof line, f)) {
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
        else if (mode == 3) p->b = 1;
        else{
            if(sscanf(line + pos, "%d %n", &p->b, &c) < 1) continue;
            pos+=c;
        }
        strncpy(p->name, line + pos, sizeof p->name - 1);
        p->name[sizeof p->name-1] = '\0';
        p->name[strcspn(p->name, "\r\n")] = '\0';
        p->x = 0;
        p->r = (double)p->v/p->w;
        (*n)++;
    }
    fclose(f);
    return 1;
}

int cmpRatio(const void *p, const void *q){
    const Item *x = p, *y = q;
    long d=(long)y->v * x->w - (long)y->w * x->v;
    if(d) return d > 0 ? 1 : -1;
    return x->id - y->id;
}

int greedy(int n, int m){
    for(int i=1; i<=n; i++){
        int k = m/a[i].w;
        if(k > a[i].b) k = a[i].b;
        a[i].x = k;
        m-=k * a[i].w;
    }
    return m;
}

void printResult(int n, int m, int mode){
    int tw = 0, tv=0;
    printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
    printf("|%-3s|%-21s|%-11s|%-7s|%-7s|%-9s|%-9s|\n", 
        "STT", "Ten do vat", "Trong luong", "Gia tri", "Don gia", "So luong", "Phuong an");
    printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
    for(int i=1; i<=n; i++){
        char lim[12];
        if(mode == 1) strcpy(lim, "No limit");
        else          sprintf(lim, "%d", a[i].b);
        printf("| %-2d| %-20s|%11d|%7d|%7.2f|%9s|%9d|\n", 
            i, a[i].name, a[i].w, a[i].v, a[i].r, lim, a[i].x);
        tw+=a[i].w * a[i].x;
        tv+=a[i].v * a[i].x;
    }
    printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
    printf("Phuong an (theo thu tu don gia giam dan): X(");
    for(int i=1;i<=n;i++){
        printf("%d%s", a[i].x, i < n ? "," : ")\n");
    }
    printf("Weight = %5d\n", m);
    printf("Total weight = %5d\n", tw);
    printf("Total value = %5d\n", tv);
}

int main(){
    int n,m,mode=3;
    readFile("CaiBalo3.txt", mode, &n, &m);
    qsort(&a[1], n, sizeof(Item), cmpRatio);
    greedy(n,m);
    printResult(n,m,mode);
    return 0;
}

