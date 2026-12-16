#include<cstdio>
int main(){
	long long D;
	scanf("%lld",&D);
	int ans=0;
	for(long long x=0;x*10<=D;x++){
		for(long long y=x;y*10<=D;y++){
			for(long long z=y;z*10<=D;z++){
				long long N=x*100+y*10+z;
				if(N*100+x+y==N+D){
					ans++;
				}
			}
		}
	}
	printf("%d\n",ans);
	return 0;
}
