#include <stdio.h>

int main(){
	int n;
	char s[20];
	while(scanf("%d %s", &n, s), n){
		long long m = 0;
		for(int i=0; s[i]; i++){
			if(s[i] >= 'A') m = m * n + (s[i] - 'A' + 10);
			else m = m * n + (s[i] - '0');
		}
		long long ans = 0;
		for(long long i=n; m/i>=1; i*=n) ans += m/i;
		printf("%lld\n", ans);
	}
}
