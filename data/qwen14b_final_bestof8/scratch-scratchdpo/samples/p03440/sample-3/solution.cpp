#include<cstdio>
#include<algorithm>
int n,m,a[100005],f[100005];
int find(int x){return f[x]==x?x:f[x]=find(f[x]);}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++)scanf("%d",&a[i]),f[i]=i;
	for(int i=1,x,y;i<=m;i++)scanf("%d%d",&x,&y),f[find(x)]=find(y);
	int cnt=0,minv=-1;
	for(int i=0;i<n;i++)if(find(i)==i)cnt++,minv=minv==-1?a[i]:std::min(minv,a[i]);
	if(cnt==1)puts("0");
	else if(cnt>m+1)puts("Impossible");
	else printf("%d\n",minv);
	return 0;
}
