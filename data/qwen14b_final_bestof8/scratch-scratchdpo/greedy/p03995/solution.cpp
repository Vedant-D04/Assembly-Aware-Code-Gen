#include<cstdio>
int R,C,N,r,c,a;
int main(){
	scanf("%d%d%d",&R,&C,&N);
	while(N--){
		scanf("%d%d%d",&r,&c,&a);
		if((r+c)%2==0){
			if(a!=0)return printf("No\n"),0;
		}
		else{
			if(a!=1)return printf("No\n"),0;
		}
	}
	return printf("Yes\n"),0;
}
