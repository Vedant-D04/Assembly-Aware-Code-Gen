#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
int n,m,f[100005],a[100005],b,c,d;
long long ans;
int find(int x){
	return f[x]==x?x:f[x]=find(f[x]);
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)f[i]=i,a[i]=-1;
	while(m--){
		scanf("%d%d",&b,&c);
		if(find(b)==find(c))continue;
		f[find(b)]=find(c);
		n--;
	}
	for(int i=1;i<=n;++i)a[i]=a[i+1];
	sort(a+1,a+n+1);
	if(n==1){printf("0");return 0;}
	if(n>1&&a[n]==-1){printf("Impossible");return 0;}
	for(int i=n;i>=2;--i)ans+=a[i];
	printf("%lld",ans);
}
