#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;

int main(){
	ll K,A,B;
	scanf("%lld %lld %lld",&K,&A,&B);
	ll res = K;
	if(B>A+1){
		ll tmp = K/(A+1);
		ll rest = K%(A+1);
		res += tmp*B - tmp*A;
		if(rest >= A){
			res += rest-A+1;
		}
	}
	printf("%lld\n",res);
	return 0;
}
