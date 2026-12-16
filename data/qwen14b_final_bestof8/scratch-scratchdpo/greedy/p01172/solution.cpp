#include<cstdio>
int main(){
	int x,y;
	while(scanf("%d%d",&x,&y),x||y){
		int a=x%y,b=0,c=0,d[1000000]={0};
		while(!d[a]){
			d[a]=++c;
			a*=10;
			b=a/y;
			a%=y;
		}
		printf("%d %d\n",c-d[a],d[a]?c-d[a]:0);
	}
	return 0;
}
