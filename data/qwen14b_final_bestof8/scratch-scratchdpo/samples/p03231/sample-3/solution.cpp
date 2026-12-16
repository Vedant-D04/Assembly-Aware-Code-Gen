#include <cstdio>
int N, M;
char s[100010], t[100010];
int main(){
	scanf("%d%d%s%s", &N, &M, s, t);
	if(N > M){
		int x = M;
		M = N;
		N = x;
		char *x = s;
		s = t;
		t = x;
	}
	for(int i=0;i<N;++i)
		if(s[i] != t[i % M])
			return printf("-1\n"), 0;
	return printf("%d\n", N*M/__gcd(N, M));
}
