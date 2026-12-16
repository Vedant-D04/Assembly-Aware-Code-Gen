#include<cstdio>
int n,m,i,t,a[200001],b[200001];
int main(){
	scanf("%d%d",&n,&m);
	for(i=1;i<=n;++i)a[i]=b[i]=i;
	for(i=1;i<=m;++i){
		scanf("%d",&t);
		for(;a[t]!=t;t=a[t]);
		if(b[t]==t){printf("%d\n",t);continue;}
		a[b[t]]=a[t];b[a[t]]=b[t];
		a[t]=1;b[1]=t;printf("%d\n",t);
	}
	return 0;
}
