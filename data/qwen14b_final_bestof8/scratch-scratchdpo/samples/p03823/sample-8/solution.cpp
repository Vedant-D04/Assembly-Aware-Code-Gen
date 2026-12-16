#include<cstdio>
using namespace std;
#define LL long long
const int N=1e5+10;
const LL mod=1e9+7;
int n,a,b;
LL s[N];
int main(){
	scanf("%d%d%d",&n,&a,&b);
	for(int i=1;i<=n;i++)scanf("%lld",&s[i]);
	int cnt=1;
	for(int i=2;i<=n;i++){
		if(s[i]-s[i-1]>=a)cnt++;
	}
	printf("%d\n",((1<<cnt)-2+mod)%mod);
	return 0;
}
