#include<cstdio>
int n,x,y;
bool flag;
main(){
	scanf("%d",&n);
	while(n-1--){
		scanf("%d%d",&x,&y);
		if(flag==0){
			if(x==1||y==1)
				flag=1;
		}
	}
	if(flag)
		printf("Alice");
	else
		printf("Bob");
}
