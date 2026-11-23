#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define N 100
#define INF 3.4e38

typedef struct {float length; int first, last;}Edge;
typedef struct {int n; Edge E[N][N];} Graph;
Edge result[N];

void readFile(Graph *G){
    FILE *f = fopen("TSP1.txt", "r");
    fscanf(f, "%d", &G->n);
    for(int i = 0; i < G->n; i++){
        for(int j = 0; j < G->n; j++){
            fscanf(f, "%f", &G->E[i][j].length);
            G->E[i][j].first = i;
            G->E[i][j].last = j;
        }
    }
    fclose(f);
}

void printGraph(Graph *G){
    printf("Weight matrix:\n");
    for(int i = 0; i < G->n; i++){
        for(int j = 0; j < G->n; j++){
            printf(" %c%c =%5.2f ", G->E[i][j].first + 'a', G->E[i][j].last + 'a', G->E[i][j].length);
        }
        printf("\n");
    }
}

void printResult(Edge res[], int n){
    float sum = 0;
    printf("Solution:\n");
    for(int i = 0; i < n; i++){
        printf(" %c%c =%5.2f", res[i].first + 'a', res[i].last + 'a', res[i].length);
        printf("\n");
        sum+=res[i].length;
    }
    printf("Tong do dai =%5.2f\n", sum);
}

int isCycle(Edge res[], int i, int next){
    for(int j = 0; j < i; j++){
        if(next == res[j].first) return 1;
    }
    return 0;
}

float lowerBound(Graph *G, float cost, int level){
    float min = INF;
    for(int i = 0; i < G->n; i++)
        for(int j = 0; j < G->n; j++)
            if(i != j && G->E[i][j].length < min)
                min = G->E[i][j].length;
    return cost + (G->n - level) * min;
}

void updateResult(Graph *G, float cost, float *best, Edge res[]){
    int n = G->n;
    res[n-1] = G->E[res[n-2].last][res[0].first];
    cost += res[n-1].length;
    if(cost < *best){
        *best = cost;
        for(int i = 0; i < n; i++) result[i] = res[i];
    }
}

void solveTSP(Graph *G, int i, int cur, float pCost, float *best, Edge res[]){
    for(int next = 0; next < G->n; next++){
        if(next == cur || isCycle(res, i, next)) continue;
        float cost = pCost + G->E[cur][next].length;
        if(lowerBound(G, cost, i+1) >= *best) continue;
        res[i] = G->E[cur][next];
        if (i == G->n - 2) updateResult(G, cost, best, res);
        else solveTSP(G, i+1, next, cost, best, res);
    }
}

int main(){
    Graph G;
    Edge x[N];
    float best = INF;
    readFile(&G);
    printGraph(&G);
    solveTSP(&G, 0, 0, 0, &best, x);
    printResult(result, G.n);
    return 0;
}

