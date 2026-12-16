#include<stdio.h>
#include<math.h>

int main(){
	long long N;
	scanf("%lld",&N);
	long long ans=1e10;
	for(long long i=1;i*i<=N;i++){
		if(N%i==0){
			ans=fmin(ans,fmax(log10(i)+1,log10(N/i)+1));
		}
	}
	printf("%lld\n",ans);
	return 0;
}
