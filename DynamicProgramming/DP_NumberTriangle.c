#include <stdio.h>

#define MAXN 100
#define NEG -1e9
int a[MAXN + 2][MAXN + 2]; //a[i][j], 1 <= j <= i
int F[MAXN + 2][MAXN + 2]; 
int X[MAXN + 2][MAXN + 2]; 
int res[MAXN + 2];

int readFile(const char *fn, int *n){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    *n = 0;
    for(int i=1; i<=MAXN; i++){
        for(int j=1; j <= i; j++)
            if(fscanf(f, "%d", &a[i][j]) != 1){fclose(f); return *n > 0;}
        *n = i; // row i is complete;
    }
    fclose(f);
    return 1;
}

void printTriangle(int n){
    printf("Tam giac so da cho:\n");
    for(int i = 1; i <= n; i++){
        for(int j=1; j<=i; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }
}

void createTable(int n){
    for(int i = 0; i<= n+1; i++)
        for(int j = 0; j <= i; j++) F[i][j] = NEG;
    F[0][1] = 0;

    for(int i = 1; i <= n; i++)
        for(int j = 0; j <= i; j++){
            int k = j;
            for(int c = j-1; c <= j + 1; c++)
                if(F[i-1][c] > F[i-1][k]) k = c;
            F[i][j] = F[i-1][k] + a[i][j];
            X[i][j] = k;
        }
}

void printTable(int n){
    printf("Dynamic programming table:\n");
    for(int i = 1; i<=n; i++){
        for(int j =1; j<=i; j++)
            printf("%5d", F[i][j]);
        printf("\n");
    }
}

void searchTable(int n){
    int j = 1;
    for(int c = 2; c <= n; c++)
        if(F[n][c] > F[n][j]) j = c;
    for(int i = n; i >= 1; i--){
        res[i] = a[i][j];
        j = X[i][j];
    }
}

void printResult(int n){
    int sum = 0;
    printf("Solution is the path through these numbers:\n");
    for(int i = 1; i<=n;i++){
        printf("%d%s", res[i], i<n ? " -> " : "\n");
        sum+= res[i];
    }
    printf("Total = %d\n", sum);
}

int main(){
    int n;
    readFile("numbertriangle.txt", &n);
    printTriangle(n);
    createTable(n);
    printTable(n);
    searchTable(n);
    printResult(n);
    return 0;
}
