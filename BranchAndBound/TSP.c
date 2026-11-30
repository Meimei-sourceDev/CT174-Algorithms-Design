#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 20
#define INF 1e9

int     n;
double  w[MAXN][MAXN]; //distance between city i and j
int     tour[MAXN];    //result

int readFile(const char *fn){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    if(fscanf(f, "%d", &n) != 1 || n > MAXN){
        fclose(f);
        return 0;
    }
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)  
            if(fscanf(f, "%lf", &w[i][j]) != 1){
                fclose(f);
                return 0;
            }
    fclose(f);
    return 1;
}

void printMatrix(){
    printf("Ma tran trong so cua do thi:\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++)
            printf(" %c%c =%5.2f ", 'a'+i, 'a'+j, w[i][j]);
        printf("\n");
    }
}

void printResult(){
    double sum = 0;
    printf("Phuong an tim duoc:\n");
    for(int i = 0; i < n; i++){
        int u = tour[i], v = tour[(i+1) % n];
        printf(" %c%c = %5.2f\n", 'a' + u, 'a' + v, w[u][v]);
        sum+=w[u][v];
    }
    printf("Chu trinh:\n ");
    for(int i = 0; i < n; i++)
        printf("%c -> ", 'a' + tour[i]);
    printf("%c\n", 'a'+tour[0]);
    printf("Tong do dai cac canh cua chu trinh = %5.2f\n\n", sum);
}

double  best, minEdge;
int     cur[MAXN], bestTour[MAXN], used[MAXN];
void branchBound(int i, double cost){
    int u = cur[i-1];
    if(i == n){
        double total = cost + w[u][cur[0]];
        if(total < best){
            best = total;
            memcpy(bestTour, cur, sizeof cur);
        }
        return;
    }
    for(int v = 0; v < n; v++){
        if(used[v]) continue;
        double nc = cost + w[u][v];
        double lb = nc + (n-i) * minEdge;
        if(lb >= best) continue;
        used[v] = 1;
        cur[i] = v;
        branchBound(i + 1, nc);
        used[v] = 0;
    }
}

void solveBB(int start){
    minEdge = INF;
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            if(i != j && w[i][j] < minEdge) minEdge = w[i][j];
    best = INF;
    memset(used, 0, sizeof used);
    cur[0] = start;
    used[start] = 1;
    branchBound(1, 0);
    memcpy(tour, bestTour, sizeof tour);
}

int main(){
    char s;
    readFile("TSP1.txt");
    printMatrix();
    printf("Chon thanh pho xuat phat (a, b, ... %c): ", 'a' + n - 1);
    scanf(" %c", &s);
    solveBB(s - 'a');
    printResult();
}




