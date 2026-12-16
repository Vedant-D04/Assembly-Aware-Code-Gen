#include <stdio.h>
#define MAXN 32768
bool isPrime[MAXN];
int main(){
	int n;
	int i,j;
	for(i=0;i<MAXN;i++)isPrime[i]=true;
	isPrime[0]=false;isPrime[1]=false;
	for(i=2;i*i<MAXN;i++)
		if(isPrime[i])
			for(j=i*i;j<MAXN;j+=i)
				isPrime[j]=false;
	while(scanf("%d",&n),n){
		int ans=0;
		for(i=2;i<=n/2;i++)
			if(isPrime[i]&&isPrime[n-i])
				ans++;
		printf("%d\n",ans);
	}
	return 0;
}
