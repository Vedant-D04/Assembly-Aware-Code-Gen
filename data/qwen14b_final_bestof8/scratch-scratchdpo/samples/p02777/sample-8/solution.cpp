#include <cstdio>
int main(){
	int A,B;
	char S[11],T[11],U[11];
	scanf("%s%s%d%d%s",S,T,&A,&B,U);
	if(strcmp(U,S)==0) printf("%d %d\n",A-1,B);
	else printf("%d %d\n",A,B-1);
}
