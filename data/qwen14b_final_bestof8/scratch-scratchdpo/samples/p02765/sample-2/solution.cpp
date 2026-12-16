#include<stdio.h>
int main(){
	int n,r;
	scanf("%d %d",&n,&r);
	if(n<10){
		printf("%d",r+100*(10-n));
	}
	else{
		printf("%d",r);
	}
	return 0;
}
