#include <cstdio>
#include <algorithm>
using namespace std;
 
int n, c, k;
int t[100000];
 
int main(){
	scanf("%d%d%d", &n, &c, &k);
	for(int i=0; i<n; i++)
		scanf("%d", &t[i]);
	sort(t, t+n);
	int ans = 0;
	for(int i=0; i<n; i+=c){
		ans++;
		int end = t[i] + k;
		while(i+c < n && t[i+c] <= end)
			i += c;
	}
	printf("%d\n", ans);
	return 0;
}
