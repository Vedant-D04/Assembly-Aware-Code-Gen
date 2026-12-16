#include <cstdio>
char S[11],T[11],U[11];
int A,B;
int main(){
	scanf("%s %s",&S,&T);
	scanf("%d %d",&A,&B);
	scanf("%s",U);
	if(!strcmp(S,U)) A--;
	else B--;
	printf("%d %d",A,B);
	return 0;
}
