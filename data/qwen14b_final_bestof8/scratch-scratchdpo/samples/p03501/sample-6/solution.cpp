#include <stdio.h>

int main(){
	int n,a,b;
	scanf("%d %d %d",&n,&a,&b);
	int plan1 = a*n;
	int plan2 = b;
	if(plan1<=plan2){
		printf("%d\n",plan1);
	}else{
		printf("%d\n",plan2);
	}
	return 0;
}
