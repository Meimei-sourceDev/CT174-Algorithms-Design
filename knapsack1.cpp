#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100

typedef struct{
	int w, v, qty;
	float ppu; //price per unit;
	char name[25];
	int limit; // limit of each unit;
}Item;

void swap(Item *a, Item *b){
	Item t = *a;
	*a = *b;
	*b = t;
}

void sort(Item *a, int n){
	for(int i = 0; i < n-1; i++)
		for(int j = i+1; j < n; j++)
			if(a[i].ppu < a[j].ppu) swap(&a[i], &a[j]);
}

/*Unlimited w, v, name;
Limited w, v, , limit, name;
0-1, w, v, name;
*/

int readFile(const char *filename, Item **a, int *n, int *m, int type){
	FILE *f = fopen(filename, "r");
	if(!f){
		printf("ERROR: unable to read file\n");
		return 0;
	}
	if(fscanf(f, "%d", m) != 1){
		fclose(f);
		return 0;
	}
	*a = NULL;
	int i = 0;
	Item temp;
	while(1){
		int read = 0;
		if(type == 2){
			read = (fscanf(f, "%d %d %d %24[^\r\n]", &temp.w, &temp.v, &temp.limit, &temp.name) == 4);
		}else {
			read = (fscanf(f, "%d %d %24[^\r\n]", &temp.w, &temp.v, &temp.name) == 3);
			if(read){
				temp.limit = (type == 3) ? 1 : (*m / temp.w);
			}
		}
		if(!read) break;
		temp.ppu = (float)temp.v / temp.w;
		temp.qty = 0;
		
		Item *resized = (Item*)realloc(*a, sizeof(Item) * (i+1) );
		if(!resized){
			free(*a);
			fclose(f);
			return 0;
		}
		*a = resized;
		(*a)[i++] = temp;
	}
	*n = i;
	fclose(f);
	return 1;
}

float upperBound(Item *a, int n, int i, float curVal, int remain){
	if(i == n-1) return curVal;
	return curVal + remain * a[i + 1].ppu;
}
void updateLargest(Item *a, int n, float curVal, int x[], float *finalRes){
	if(curVal > *finalRes){
		*finalRes = curVal;
		for(int i = 0; i < n; i++){
			a[i].qty = x[i];
		}
	}
}

void solveBranchAndBound(Item *a, int n, float pVal, int m, int x[], int i, float *finalRes){
	int maxTake = m / a[i].w;
	if(a[i].limit < maxTake){
		maxTake = a[i].limit;
	}
	for(int j = maxTake; j >= 0; j--){
		float curVal = pVal + j * a[i].v;
		int remain = m - j * a[i].w;
		float unbound = upperBound(a, n, i, curVal, remain);
		
		if(unbound > *finalRes){
			x[i] = j;
			if(i == n-1 || remain == 0) {
				updateLargest(a, n, curVal, x, finalRes);
			}
			else{
				solveBranchAndBound(a, n, curVal, remain, x, i+1, finalRes);
			}
		}
		x[i] = 0;
	}
}

void printChart(Item *a, int n, int m, int type){
	int totalVal = 0, totalWeight = 0;
	
	printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
	printf("|%-3s|%-21s|%-11s|%-7s|%-7s|%-9s|%-9s|\n", 
			"STT", "Ten do vat", "Trong luong", "Gia tri", "Don gia", "So luong", "Phuong an");
	printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
	
	for(int i = 0; i < n; i++){
		char limit_str[10];
		if(type == 1){
			strcpy(limit_str, "No limit");
		}else{
			sprintf(limit_str, "%d", a[i].limit);
		}
		printf("| %-2d| %-20s|%11d|%7d|%7.2f|%9s|%9d|\n", i+1, a[i].name, a[i].w, a[i].v, a[i].ppu, limit_str, a[i].qty);
		totalVal += a[i].v * a[i].qty;
		totalWeight += a[i].w * a[i].qty;
	}
	printf("|---|---------------------|-----------|-------|-------|---------|---------|\n");
	printf("Phuong an (Theo thu tu don gia giam dan): X(");
	for(int i = 0; i < n; i++) printf("%d%s", a[i].qty, (i < n -1) ? "," : ")");
	printf("\nTrong luong cua balo = %5d\n", m);
	printf("Tong trong luong:    = %5d\n", totalWeight);
	printf("Tong gia tri         = %5d\n", totalVal);
}

int main(){
	Item *a = NULL;
	int n = 0, m = 0, type = 3;
	int x[MAXN] = {0};
	float finalRes= 0;
	const char *filename = "CaiBalo3.txt";
	if(!readFile(filename, &a, &n, &m, type) || n == 0){
		printf("Invalid input data\n");
		return 1;
	}
	sort(a, n);
	solveBranchAndBound(a, n, 0, m, x, 0, &finalRes);
	printChart(a, n, m, type);
	free(a);
	return 0;
}

