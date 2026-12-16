#include <cstdio>
using namespace std;
int n, i, t, ans;
int main() {
	scanf("%d", &n);
	for(i=1; i<=n; ++i) {
		scanf("%d", &t);
		if(t==i) ++ans;
	}
	printf("%d\n", ans);
	return 0;
}
