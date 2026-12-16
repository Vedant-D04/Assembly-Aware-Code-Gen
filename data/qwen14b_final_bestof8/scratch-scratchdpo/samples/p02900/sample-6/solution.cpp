#include<cstdio>
int n,m,tot=1,x,y;
int main(){
	scanf("%d%d",&n,&m);
	for(x=2;x*x<=n;x++)if(n%x==0){
		tot=1;for(y=x;y*y<=m;y*=x)if(m%y==0){tot++;m/=y;}
		n/=x;
	}
	if(n>1&&m%n==0)tot++;
	printf("%d\n",tot);
	return 0;
}
