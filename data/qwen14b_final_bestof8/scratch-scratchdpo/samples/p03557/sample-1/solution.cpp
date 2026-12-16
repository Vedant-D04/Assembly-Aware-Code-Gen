#include<cstdio>
#define ll long long
ll n,m,a[100005],b[100005],c[100005];
int main(){
	scanf("%lld",&n);
	for(int i=1;i<=n;i++){
		scanf("%lld%lld%lld",&a[i],&b[i],&c[i]);
	}
	ll ans=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			for(int k=1;k<=n;k++){
				if(a[i]<b[j]&&b[j]<c[k]){
					ans++;
				}
			}
		}
	}
	printf("%lld",ans);
	return 0;
}
