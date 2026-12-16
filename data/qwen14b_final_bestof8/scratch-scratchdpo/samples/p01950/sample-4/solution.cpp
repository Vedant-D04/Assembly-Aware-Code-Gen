#include<cstdio>
int n,m,i,j,k,t,a[100010],b[100010],c[100010],d[100010];
int main(){
	scanf("%d%d",&n,&m);
	for(i=1;i<=m;++i)scanf("%d%d",&a[i],&b[i]),c[a[i]]|=1<<b[i],c[b[i]]|=1<<a[i];
	k=1; a[1]=1; b[1]=1;
	for(i=1;i<=n;++i)d[i]=-1;
	d[1]=0;
	for(j=1;j<=k;++j){
		if(d[a[j]]==d[b[j]]+1)continue;
		if(d[a[j]]<d[b[j]]+1){
			d[a[j]]=d[b[j]]+1;
			t=k;
			for(i=1;i<=m;++i)
				if((c[a[j]]&(1<<b[i]))&&d[b[i]]==-1){
					++k;
					a[k]=b[i];
					b[k]=a[j];
					d[b[i]]=d[a[j]]+1;
				}
			if(k>t)j=0;
		}
	}
	if(k<n)printf("-1\n");
	else{
		k=0;
		for(i=1;i<=n;++i)k+=d[i];
		printf("%d\n",k);
	}
	return 0;
}
