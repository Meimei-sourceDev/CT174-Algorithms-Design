#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100

typedef struct{
    int val, qty;
    char name[30];
}Money;
Money m[MAXN];

int readFile(const char *fn, int *n){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    char line[200];
    (*n) = 0;
    while(fgets(line, sizeof line, f) && *n < MAXN){
        Money *p = &m[*n];
        int pos = 0;
        if(sscanf(line, "%d %n", &p->val, &pos) < 1 || p->val <= 0) continue;

        strncpy(p->name, line + pos, sizeof p->name - 1);
        p->name[sizeof p->name - 1] = '\0';
        p->name[strcspn(p->name, "\r\n")] = '\0';
        p->qty = 0;
        (*n)++;
    }
    fclose(f);
    return 1;
}

int cmpDesc(const void *p, const void *q){
    return ((const Money *)q)->val - ((const Money *)p)->val;
}

int greedy(int n, int t){
    for(int i = 0; i < n && t > 0; i++){
        m[i].qty = t/m[i].val;
        t-=m[i].qty * m[i].val;
    }
    return t;
}

void printResult(int n, int t){
    int paid = 0, k = 1;
    printf("|---|---------------------|----------|-------|----------|\n");
    printf("|%-3s|%-21s|%-10s|%-7s|%-10s|\n",
        "STT", "      Loai tien", "Menh gia", "So to", "Thanh tien");
    printf("|---|---------------------|----------|-------|----------|\n");
    for(int i=0; i<n; i++){
        if(m[i].qty){
            printf("| %-2d| %-20s| %9d|   %-4d| %9d|\n",
                k++, m[i].name, m[i].val, m[i].qty, m[i].val * m[i].qty);
            paid += m[i].val * m[i].qty;
        }
    }
    printf("|---|---------------------|----------|-------|----------|\n");
    printf("So tien can rut =%5d\n", t);
    printf("So tien da tra  =%5d\n", paid);
    printf("So tien chua tra=%5d\n", t - paid);
}

int main(){
    int n, t;
    readFile("ATM.txt", &n);
    printf("Nhap so tien can rut: ");
    scanf("%d", &t);
    qsort(m, n, sizeof(Money), cmpDesc);
    greedy(n,t);
    printResult(n,t);
    return 0;

}