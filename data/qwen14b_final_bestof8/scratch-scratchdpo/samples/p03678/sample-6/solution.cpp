#include <cstdio>
using namespace std;
int f[26], n, l, r, s[100001], cnt[26], ans[26];
int main(){
	for(int i = 0; i < 26; ++i)f[i] = 0;
	scanf("%d%d%d", &n, &l, &r);
	for(int i = 1; i <= n; ++i){
		char c;
		scanf(" %c", &c);
		s[i] = c - 'a';
		++f[s[i]];
	}
	long long len = n * 2;
	long long k = (r - l + 1);
	long long p = len / n;
	long long q = len % n;
	if(q == 0){
		for(int i = 0; i < 26; ++i)ans[i] = f[i] * k;
	}
	else{
		for(int i = 0; i < 26; ++i)ans[i] = f[i] * k;
		for(int i = 1; i <= q; ++i){
			if(i >= l && i <= r)++ans[s[i]];
		}
	}
	for(int i = 0; i < 26; ++i)printf("%d ", ans[i]);
	return 0;
}
