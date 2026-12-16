#include <stdio.h>
int main(){
	int n,m,q,i,j,a,b,x,y;
	scanf("%d%d%d",&n,&m,&q);
	int g[m+1];
	for(i=1;i<=m;i++) g[i]=0;
	for(i=1;i<=q;i++){
		scanf("%d",&a);
		g[a]++;
	}
	x=0;y=0;
	for(i=1;i<=m;i++){
		if(g[i]%n!=0){
			x++;
			y=g[i]%n;
		}
	}
	if(x==0||x==1&&y==1){
		printf("Yes");
	}else{
		printf("No");
	}
	return 0;
}
