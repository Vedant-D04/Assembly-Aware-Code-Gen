#include<cstdio>
using namespace std;
int a[100001];
int fa[100001];
int find(int x){
	if(fa[x]==x)return x;
	return fa[x]=find(fa[x]);
}
int main(){
	int n,m;
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++){
		scanf("%d",a+i);
		fa[i]=i;
	}
	while(m--){
		int x,y;
		scanf("%d%d",&x,&y);
		fa[find(x)]=find(y);
	}
	int cnt=0;
	long long ans=0;
	for(int i=0;i<n;i++){
		if(fa[i]==i){
			cnt++;
			ans+=a[i];
		}
	}
	if(cnt>1)printf("Impossible\n");
	else printf("%lld\n",ans);
	return 0;
}
