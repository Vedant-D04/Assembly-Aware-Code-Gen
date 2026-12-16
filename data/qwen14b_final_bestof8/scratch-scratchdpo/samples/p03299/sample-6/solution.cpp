#include<cstdio>
using namespace std;
const int mod=1e9+7;
int n,h[105],ans=1;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i)scanf("%d",&h[i]);
	for(int i=1;i<n;++i){
		int k=h[i]<h[i+1]?h[i]:h[i+1];
		ans=(ans*(k-1))%mod;
	}
	printf("%d",ans);
	return 0;
}
