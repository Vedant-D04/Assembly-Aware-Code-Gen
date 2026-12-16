#include<cstdio>
int n,t,x,y;
int main(){
	scanf("%d%d",&n,&t);
	scanf("%d",&x);
	for(int i=1;i<n;i++){
		scanf("%d",&y);
		if(y-x>=t)x=y;
		else x+=t;
	}
	printf("%d",x);
	return 0;
}
