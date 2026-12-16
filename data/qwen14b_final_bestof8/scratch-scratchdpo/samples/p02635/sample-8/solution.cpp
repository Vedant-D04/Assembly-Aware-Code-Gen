#include<cstdio>
#include<algorithm>
using namespace std;
int main(){
	int m=998244353,n,x,y;
	long long ans=1;
	scanf("%d%d",&n,&x);
	for(int i=1;i<=n;i++){
		scanf("%d",&y);
		ans=ans*(y+1)%m;
	}
	for(int i=1;i<=x;i++){
		ans=ans*2%m;
	}
	printf("%lld\n",ans);
	return 0;
}
