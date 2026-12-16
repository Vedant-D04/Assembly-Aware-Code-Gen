#include<stdio.h>
int main(){
	int N,A,B;
	scanf("%d%d%d",&N,&A,&B);
	int plan1=A*N;
	int plan2=B;
	if(plan1<plan2)
		printf("%d",plan1);
	else
		printf("%d",plan2);
	return 0;
}
