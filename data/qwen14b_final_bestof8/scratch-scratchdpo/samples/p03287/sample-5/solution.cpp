#include <cstdio>
using namespace std;

long long N,M,A[100005],S[100005],C[1000005];

int main()
{
	long long ans=0;
	scanf("%lld%lld",&N,&M);
	for (long long i=1;i<=N;++i)
		scanf("%lld",&A[i]);
	S[0]=0;
	for (long long i=1;i<=N;++i)
		S[i]=(S[i-1]+A[i])%M;
	C[0]=1;
	for (long long i=1;i<=N;++i)
		ans+=C[S[i]]++;
	printf("%lld\n",ans);
	return 0;
}
