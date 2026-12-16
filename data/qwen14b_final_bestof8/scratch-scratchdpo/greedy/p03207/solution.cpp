#include <cstdio>
int n, x, m;
int main() {
	scanf("%d", &n);
	while(n--) {
		scanf("%d", &x);
		if(x > m) m = x;
	}
	printf("%d\n", m/2 + 10000 - m);
	return 0;
}
