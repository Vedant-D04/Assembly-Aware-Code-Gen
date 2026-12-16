#include<cstdio>
using namespace std;
int n,m,a,b,c,d,x,y,tot[10];
int main(){
	scanf("%d%d%d",&n,&m,&a);
	for(int i=1;i<=a;i++){
		scanf("%d%d",&b,&c);
		x=max(x,b-1);y=max(y,c-1);
		d=min(d,n-b+3);c=min(c,m-c+3);
	}
	for(int i=x;i<=n-d+1;i++)
		for(int j=y;j<=m-c+1;j++)
			tot[(i==x)+(i==n-d+1)+(j==y)+(j==m-c+1)]++;
	for(int i=0;i<10;i++)printf("%d\n",tot[i]);
	return 0;
}
