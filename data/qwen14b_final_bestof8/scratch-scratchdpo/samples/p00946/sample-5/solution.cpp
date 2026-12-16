#include<cstdio>
#define MAX_N 200005
int n,m,i,x,a[MAX_N];
int main(){
	scanf("%d%d",&n,&m);
	for(i=1;i<=n;++i)a[i]=i;
	while(m--){
		scanf("%d",&x);
		for(i=x;i>1;--i)a[i]=a[i-1];
		a[1]=x;
	}
	for(i=1;i<=n;++i)printf("%d\n",a[i]);
	return 0;
}
