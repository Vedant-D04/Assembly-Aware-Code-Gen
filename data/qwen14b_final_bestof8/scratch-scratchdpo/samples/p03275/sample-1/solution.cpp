#include <cstdio>
#include <algorithm>

const int MAXN = 1e5+1;
int n, a[MAXN];

int main(){
	scanf("%d", &n);
	for(int i=1;i<=n;i++)
		scanf("%d", &a[i]);
	std::sort(a+1, a+n+1);
	int ans = a[(n+1)/2];
	for(int i=1;i<=n;i++){
		int l = 1, r = n, t;
		while(l <= r){
			t = (l+r)/2;
			if(a[t] >= a[i])
				r = t - 1;
			else
				l = t + 1;
		}
		ans = std::min(ans, a[(r+l+1)/2]);
	}
	printf("%d\n", ans);
	return 0;
}
