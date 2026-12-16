#include<cstdio>
int n,m,i,j,x,y,fa[200001],d[200001],f[200001];
int main(){
	scanf("%d%d",&n,&m);
	for(i=1;i<n;++i){
		scanf("%d%d",&x,&y);
		fa[y]=x;
	}
	for(i=1;i<=m;++i){
		scanf("%d%d",&x,&y);
		d[x]+=y;
	}
	for(i=2;i<=n;++i){
		f[fa[i]]+=d[i];
	}
	for(i=1;i<=n;++i){
		printf("%d ",d[i]+f[i]);
	}
	return 0;
}
