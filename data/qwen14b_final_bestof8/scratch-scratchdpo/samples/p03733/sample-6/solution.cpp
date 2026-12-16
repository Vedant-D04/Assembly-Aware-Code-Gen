#include <stdio.h>
int main(){
	long long n,t;
	scanf("%lld %lld",&n,&t);
	long long last=0;
	long long sum=t;
	for(int i=1;i<n;i++){
		long long cur;
		scanf("%lld",&cur);
		if(cur<=last+t){
			sum+=t-(last+t-cur);
		}
		else{
			sum+=t;
		}
		last=cur;
	}
	printf("%lld",sum);
	return 0;
}
