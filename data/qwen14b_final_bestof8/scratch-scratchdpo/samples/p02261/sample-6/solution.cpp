#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;

struct Card{
	char suit;
	int value;
};

int N;
Card A[36], B[36], C[36];

void bubble_sort(Card *A){
	for(int i=0; i<N; i++){
		for(int j=N-1; j>i; j--){
			if(A[j].value < A[j-1].value){
				swap(A[j], A[j-1]);
			}
		}
	}
}

void selection_sort(Card *A){
	for(int i=0; i<N; i++){
		int minj = i;
		for(int j=i; j<N; j++){
			if(A[j].value < A[minj].value){
				minj = j;
			}
		}
		swap(A[i], A[minj]);
	}
}

bool is_stable(Card *A, Card *B){
	for(int i=0; i<N; i++){
		for(int j=0; j<i; j++){
			if(A[i].value == A[j].value){
				if(B[i].suit != B[j].suit){
					return false;
				}
			}
		}
	}
	return true;
}

int main(){
	scanf("%d", &N);
	for(int i=0; i<N; i++){
		scanf(" %c%d", &A[i].suit, &A[i].value);
		B[i] = A[i];
		C[i] = A[i];
	}
	
	bubble_sort(A);
	selection_sort(C);
	
	for(int i=0; i<N; i++){
		if(i>0) printf(" ");
		printf("%c%d", A[i].suit, A[i].value);
	}
	printf("\n");
	printf(is_stable(A, B) ? "Stable\n" : "Not stable\n");
	
	for(int i=0; i<N; i++){
		if(i>0) printf(" ");
		printf("%c%d", C[i].suit, C[i].value);
	}
	printf("\n");
	printf(is_stable(C, B) ? "Stable\n" : "Not stable\n");
	
	return 0;
}
