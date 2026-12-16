#include <cstdio>
#include <algorithm>

using namespace std;

int main(){
	long long K, A, B;
	scanf("%lld %lld %lld", &K, &A, &B);
	if(A>=B){
		printf("%lld\n", K+1);
		return 0;
	}
	long long t = max(0LL, (K-1)/(A+B));
	printf("%lld\n", K+1+t*(B-A));
	return 0;
}
