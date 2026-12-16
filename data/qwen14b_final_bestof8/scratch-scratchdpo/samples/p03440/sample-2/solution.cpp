#include<cstdio>
int a[100005],f[100005],n,m,x,y;
int find(int x){return f[x]==x?x:f[x]=find(f[x]);}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++)scanf("%d",a+i),f[i]=i;
	while(m--)scanf("%d%d",&x,&y),f[find(x)]=find(y);
	for(int i=0;i<n;i++)if(f[i]==i)f[i]=a[i];
	int minv=1e9+7,cnt=0;
	for(int i=0;i<n;i++)if(f[i]<minv)minv=f[i],cnt++;
	if(cnt>1)puts("Impossible");
	else printf("%d\n",minv);
	return 0;
}
