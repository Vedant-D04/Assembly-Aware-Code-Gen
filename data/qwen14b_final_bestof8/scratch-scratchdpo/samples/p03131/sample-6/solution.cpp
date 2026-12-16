#include<stdio.h>
int main(){
	long long k,a,b;
	scanf("%lld%lld%lld",&k,&a,&b);
	if(a>=b)printf("%lld",k+1);
	else{
		long long x=k/(a+1),y=k%(a+1);
		printf("%lld",x*b+y+1);
	}
	return 0;
}
