#include <cstdio>
int main(){
	int N,A,B;
	scanf("%d%d%d",&N,&A,&B);
	printf("%d\n",A*N<B?A*N:B);
}
