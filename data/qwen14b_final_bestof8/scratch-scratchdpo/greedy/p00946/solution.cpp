#include<cstdio>
int a[200005],b[200005];
int main(){
	int n,m;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)a[i]=i;
	while(m--){
		int x;
		scanf("%d",&x);
		b[x]=1;
	}
	for(int i=n;i>=1;i--)if(b[i])printf("%d\n",i);
	for(int i=1;i<=n;i++)if(!b[i])printf("%d\n",i);
	return 0;
}
