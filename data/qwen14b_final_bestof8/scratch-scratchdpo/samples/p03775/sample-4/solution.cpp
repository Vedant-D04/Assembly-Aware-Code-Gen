#include<cstdio>
#include<algorithm>
typedef long long ll;
ll n,a,b;
int main(){
	scanf("%lld",&n);
	for(a=1;a*a<=n;a++){
		if(n%a==0){
			b=n/a;
			printf("%lld\n",std::max(std::log10(a)+1,std::log10(b)+1));
			return 0;
		}
	}
	return 0;
}
