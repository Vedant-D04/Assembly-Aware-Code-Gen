#include <cstdio>
#include <cstring>
using namespace std;
const int maxn=100005;
typedef long long ll;
ll mod;
int n,m,a[maxn];
ll s[maxn],ans,t[maxn];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",a+i);
		s[i]=(s[i-1]+a[i])%m;
	}
	for(int i=0;i<=n;i++){
		if(t[s[i]]==0) t[s[i]]=i+1;
		else ans+=i-t[s[i]]+1;
	}
	printf("%lld",ans);
	return 0;
}
