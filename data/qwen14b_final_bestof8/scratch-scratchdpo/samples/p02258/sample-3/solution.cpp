#include <cstdio>
#include <algorithm>
using namespace std;

int main(){
	int n;
	scanf("%d", &n);
	long long int r[n];
	for(int i=0;i<n;i++){
		scanf("%lld", &r[i]);
	}
	long long int min_r = r[0];
	long long int max_diff = -1;
	for(int i=1;i<n;i++){
		max_diff = max(max_diff, r[i]-min_r);
		min_r = min(min_r, r[i]);
	}
	printf("%lld\n", max_diff);
	return 0;
}
