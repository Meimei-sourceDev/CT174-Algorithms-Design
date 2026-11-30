#include <stdio.h>
#include <stdlib.h>

#define MAXN 100
typedef int keytype;
typedef float othertype;
typedef struct{keytype key; othertype other; } record;

record a[MAXN];

void swap(record *a, record *b) {record t=*a; *a=*b; *b=t;}

int readFile(const char *fn, record a[],  int *n){
    FILE *f = fopen(fn, "r");
    if(!f) return 0;
    *n = 0;
    while(fscanf(f, "%d %f", &a[*n].key, &a[*n].other) == 2 && *n < MAXN){
        (*n)++;
    }
    fclose(f);
    return 1;
}

void printData(record a[], int n){
    for(int i=0; i<n; i++){
        printf("%3d %5d %8.2f\n", i+1, a[i].key, a[i].other);
    }
}

//selection sort
void selectionSort(record a[], int n){
    for(int i = 0; i < n - 1; i++){
        int low = i;
        for(int j = i + 1; j < n; j++)
            if(a[j].key < a[low].key) low = j;
        swap(&a[i], &a[low]);
    }
}

//bubble sort
void bubbleSort(record a[], int n){
    for(int i = 0; i < n - 1; i++)
        for(int j = n - 1; j > i; j--)
            if(a[j].key < a[j-1].key) swap(&a[j],&a[j-1]); 
}

//insertionSort
void insertionSort(record a[], int n){
    for(int i = 1; i < n; i++)
        for(int j = i; j > 0 && a[j].key < a[j-1].key; j--)
            swap(&a[j], &a[j-1]);
}

void pushDown(record a[], int first, int last){
    int f = first;
    while(2 * f + 1 <= last){
        int c = 2 * f + 1;
        if(c < last && a[c+1].key > a[c].key) c++;
        if(a[f].key >= a[c].key) return;
        swap(&a[f], &a[c]);
        f = c;
    }
}

void heapSort(record a[], int n){
    for(int i = n/2-1; i>=0; i--)
        pushDown(a, i, n-1);
    for(int i = n - 1; i>=1; i--){
        swap(&a[0], &a[i]);
        pushDown(a, 0, i - 1);
    }
}

//quickSort
int findPivot(record a[], int i, int j){
    for(int k = i+1; k <= j; k++)
        if(a[k].key != a[i].key)
            return a[k].key < a[i].key ? k : i;
    return -1;
}

int partition(record a[], int l, int r, keytype pivot){
    while(l <= r){
        while(a[l].key <= pivot) l++;
        while(a[r].key > pivot) r--;
        if(l < r) swap(&a[l], &a[r]);
    }
    return l;
}

void quickSort(record a[], int i, int j){
    int p = findPivot(a, i, j);
    if(p == -1) return;
    int k = partition(a, i, j, a[p].key);
    quickSort(a, i, k - 1);
    quickSort(a, k, j);
}

int main(){
    int n;
    readFile("data.txt", a, &n);
    printf("Du lieu ruoc khi sap xep:\n");
    printData(a, n);
    //heapSort(a, n);
    //quickSort(a, 0, n - 1);
    selectionSort(a, n);
    printf("Sau khi sap xep:\n");
    printData(a, n);
}