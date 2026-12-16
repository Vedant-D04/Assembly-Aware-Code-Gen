#include<cstdio>
using namespace std;
int n,m,x,y;
long long ans,a[100001];
bool v[100001];
int main(){
	for(scanf("%d%d",&n,&m);m;--m){
		scanf("%d%d",&x,&y);
		v[x]=v[y]=1;
	}
	if(n-v[0]==1)puts("0");
	else if(n-v[0]<m+1)puts("Impossible");
	else{
		for(int i=0;i<n;++i)scanf("%lld",a+i);
		for(int i=0;i<n;++i)if(!v[i]){
			int mi=i;
			for(int j=i+1;j<n;++j)if(a[j]<a[mi]&&!v[j])mi=j;
			ans+=a[mi];v[mi]=1;
		}
		printf("%lld\n",ans);
	}
	return 0;
}
