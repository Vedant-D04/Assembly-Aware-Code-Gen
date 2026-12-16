#include <cstdio>
long long k,a,b;
int main(){
	scanf("%lld%lld%lld",&k,&a,&b);
	if(b-a<=2)return printf("%lld\n",k+1),0;
	printf("%lld\n",1LL*(k-1)/2*b+(k-1)%2+a+1);
	return 0;
}
