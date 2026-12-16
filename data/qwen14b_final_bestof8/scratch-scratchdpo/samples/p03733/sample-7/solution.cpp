#include <cstdio>
using namespace std;

int main(){
	long long n,t;
	scanf("%lld %lld",&n,&t);
	long long ti=0;
	long long ans=0;
	for(int i=0;i<n;i++){
		long long nt;
		scanf("%lld",&nt);
		ans+=nt-ti;
		if(ti+nt>t)ans-=ti+nt-t;
		ti=nt;
	}
	printf("%lld\n",ans+t);
	return 0;
}
