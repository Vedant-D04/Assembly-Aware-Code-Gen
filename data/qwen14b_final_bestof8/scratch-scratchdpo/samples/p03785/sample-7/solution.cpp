#include<cstdio>
#include<algorithm>

const int MAXN=100010;
int n,C,K,t[MAXN];
long long ans;
int main(){
	scanf("%d%d%d",&n,&C,&K);
	for(int i=1;i<=n;i++) scanf("%d",&t[i]);
	std::sort(t+1,t+n+1);
	for(int i=1;i<=n;i++){
		ans++;
		int lim=t[i]+K;
		int l=i,r=n;
		while(l<r){
			int mid=(l+r)>>1;
			if(t[mid]<=lim) l=mid+1;
			else r=mid;
		}
		i=l-1;
	}
	printf("%lld\n",ans);
	return 0;
}
