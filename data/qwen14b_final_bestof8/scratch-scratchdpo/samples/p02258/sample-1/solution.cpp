#include <cstdio>
#include <algorithm>

int main(){
	int n, r, max_dif = -1, min_r;
	scanf("%d", &n);
	scanf("%d", &min_r);
	for(int i=1; i<n; i++){
		scanf("%d", &r);
		max_dif = std::max(max_dif, r-min_r);
		min_r = std::min(min_r, r);
	}
	printf("%d\n", max_dif);
	return 0;
}
