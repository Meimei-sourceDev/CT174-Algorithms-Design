#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXN 50
#define MAXM 100
#define INF 1e9

typedef struct{
    int w,v,b,x;
    char name[30];
}Item;

Item a[MAXN + 1];
int F[MAXN + 1][MAXM + 1];
int X[MAXN + 1][MAXM + 1];

int readFile(const char *fn, int mode, int *n, int *m){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    char line[200];
    fgets(line, sizeof line, f);
    sscanf(line, "%d", m);

    (*n) = 0;
    while(fgets(line, sizeof line, f) && *n < MAXN){
        Item *p = &a[*n + 1];
        int pos = 0, c = 0;
        if(sscanf(line, "%d %d %n", &p->w, &p->v, &pos) < 2) continue;
        if(mode == 1) p->b = INF;
        else if(mode == 3) p->b = 1;
        else{
            if(sscanf(line + pos, "%d %n", &p->b, &c) < 1) continue;
            pos+=c;
        }
        strcpy(p->name, line + pos);
        p->name[sizeof p->name - 1] = '\0';
        p->name[strcspn(p->name, "\r\n")] = '\0';
        p->x = 0;
        (*n)++;
    }
    fclose(f);
    return 1;
}

void printLine(const int w[], int k){
    for(int i = 0; i <= k; i++){
        putchar('|');
        for(int j = 0; j < w[i]; j++)
            putchar('-');
    }
    printf("|\n");
}

void createTable(int n, int m){
    for(int j = 0; j <= m; j++){F[0][j] = X[0][j] = 0;};
    for(int i = 1; i <= n; i++){
        for(int j = 0; j <= m; j++){
            F[i][j] = F[i-1][j];
            X[i][j] = 0;
            int kmax = j / a[i].w;
            if(kmax > a[i].b) kmax = a[i].b;
            for(int k = 1; k <= kmax; k++){
                int val = F[i-1][j - k*a[i].w] + k*a[i].v;
                if(val > F[i][j]){ F[i][j] = val; X[i][j] = k;}
            } 
        }
    }
}

void searchTable(int n, int m){
    for(int i = n; i >= 1; i--){
        a[i].x = X[i][m];
        m-= a[i].x * a[i].w;
    }
}

void printTable(int n, int m){
    int w[MAXM + 2] = {3};
    for(int j = 1; j <= m + 1; j++) w[j] = 6;
    
    printf("Bang quy hoach dong:\n");
    printLine(w, m + 1);
    printf("|i\\j");
    for(int j = 0; j <= m; j++) printf("|  %-4d", j);
    printf("|\n");
    printLine(w, m + 1);
    for(int i = 0; i <= n; i++){
        printf("|%3d", i);
        for(int j = 0; j <= m; j++) printf("|%3d %2d", F[i][j], X[i][j]);
        printf("|\n");
    }
    printLine(w, m + 1);
    printf("\n");
}


void printResult(int n, int m){
    int tw = 0, tv = 0;
    int w[] = {3, 21, 11, 7, 9};
    printf("Phuong an cai balo:\n");
    printLine(w, 4);
    printf("|%-3s|%-21s|%-11s|%-7s|%-9s|\n",
        "STT", "Ten do vat", "Trong luong", "Gia tri", "Phuong an");
    printLine(w, 4);
    for(int i = 1; i <= n; i++){
        printf("| %2d| %20s|%11d|%7d|%9d|\n", i, a[i].name, a[i].w, a[i].v, a[i].x);
        tw+= a[i].x * a[i].w;
        tv+= a[i].v * a[i].x;
    }
    printLine(w, 4);
    printf("Trong luong cua balo da cho =%5d\n", m);
    printf("Tong trong luong            =%5d\n", tw);
    printf("Tong gia tri                =%5d\n", tv);
}

int main(){
    int mode = 1, n, m;
    readFile("QHD_CaiBalo.inp", mode, &n, &m);
    createTable(n, m);
    printTable(n, m);
    searchTable(n, m);
    printResult(n, m);
    return 0;
}
