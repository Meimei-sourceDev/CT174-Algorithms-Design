#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*Key idea:
F[i][j] = max( F[i-1][j - k*w[i]] + k*v[i] ) 0 <= k <= kmax
*/

#define MAXN 50
#define MAXM 100
#define INF  1e9

typedef struct{
    int w, v, b, x; //w:trong luong, v:gia tri, b:so luong, x:phuong an
    char name[30];
}Item;

Item a[MAXN + 1];
int F[MAXN + 1][MAXM + 1]; //F[i][j] gia tri lon nhat khi xet 1 vat dau, suc chua j
int X[MAXN + 1][MAXM + 1]; //X[i][j] so luong vat i da chon


int readFile(const char *fn, int mode, int *n, int *m){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    char line[200];
    fgets(line, sizeof line, f);
    sscanf(line, "%d", m);
    
    *n = 0;
    while(fgets(line, sizeof line, f) && *n < MAXN){
        Item *p = &a[*n + 1];
        int pos = 0, c = 0;
        if(sscanf(line, "%d %d %n", &p->w, &p->v, &pos) < 2) continue;

        if(mode == 1)       p->b = INF;
        else if(mode == 3)  p->b = 1;
        else {
            sscanf(line + pos, "%d %n", &p->b, &c);
            pos += c;
        }

        strcpy(p->name, line + pos);
        p->name[strcspn(p->name, "\r\n")] = '\0';
        p->x = 0;
        (*n)++;
    }
    fclose(f);
    return 1;
}

//step 1: create table
void createTable(int n, int m){
    for (int j = 0; j <= m; j++) F[0][j] = X[0][j] = 0;

    for (int i = 0; i <= n; i++)
        for(int j = 0; j <= m; j++){
            F[i][j] = F[i-1][j]; //k = 0
            X[i][j] = 0;
            int kmax = j / a[i].w;
            if(kmax > a[i].b) kmax = a[i].b;
            for(int k = 1; k <= kmax; k++){
                int val = F[i-1][j - k*a[i].w] + k*a[i].v;
                if (val > F[i][j]) {F[i][j] = val; X[i][j] = k;}
            }
        }
}

//step 2: search
void searchTable(int n, int m){
    for(int i = n; i >= 1; i--){
        a[i].x = X[i][m];
        m -= a[i].x * a[i].w;
    }
}

void printLine(int m){
    printf("!---");
    for(int j = 0; j <= m; j++) printf("|------");
    printf("|\n");
} 

//optional: print the table
void printTable(int n, int m){
    printf("Bang quy hoach dong (F X):\n");
    printLine(m);
    printf("|i\\j");
    for(int j = 0; j <= m; j++) printf("|  %-4d", j);
    printf("|\n");
    printLine(m);
    for(int i = 0; i <= n; i ++){
        printf("|%3d", i);
        for(int j = 0; j <= m; j++) printf("|%3d %2d", F[i][j], X[i][j]);
        printf("|\n");
    }
    printLine(m);
    printf("\n");
}

void printResult(int n, int m, const char *title){
    int tw = 0, tv = 0;
    printf("Phuong an cai balo - %s:\n", title);
    printf("|---|---------------------|-----------|-------|---------|\n");
    printf("|%-3s|%-21s|%-11s|%-7s|%-9s|\n", "STT", "       Ten do vat","Trong luong","Gia tri","Phuong an");
    printf("|---|---------------------|-----------|-------|---------|\n");
    for(int i = 1; i <= n; i++){
        printf("| %-2d| %-20s|%11d|%7d|%9d|\n", i, a[i].name, a[i].w, a[i].v, a[i].x);
        tw += a[i].w * a[i].x;
        tv += a[i].v * a[i].x;
    }
    printf("|---|---------------------|-----------|-------|---------|\n");
    printf("Trong luong cua balo    =%5d\n", m);
    printf("Tong trong luong        =%5d\n", tw);
    printf("Tong gia tri            =%5d\n", tv);
}

int main(){
    const char *title[] = {"", "Unbounded", "Bounded", "0-1"};
    int mode = 2, n, m;
    readFile("QHD_CaiBalo2.inp", mode, &n, &m);
    createTable(n, m);
    printTable(n, m);
    searchTable(n, m);
    printResult(n, m, title[mode]);
    return 0;
}