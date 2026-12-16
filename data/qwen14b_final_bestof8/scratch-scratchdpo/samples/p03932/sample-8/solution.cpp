#include <cstdio>
#include <algorithm>
using namespace std;

int n, m;
int a[200][200];
int ans;

int main(){
	scanf("%d%d", &n, &m);
	for(int i=0; i<n; i++) for(int j=0; j<m; j++) scanf("%d", &a[i][j]);
	for(int i=0; i<n; i++){
		int s = 0;
		for(int j=0; j<m; j++) s += a[i][j];
		ans = max(ans, s);
	}
	for(int j=0; j<m; j++){
		int s = 0;
		for(int i=0; i<n; i++) s += a[i][j];
		ans = max(ans, s);
	}
	printf("%d\n", ans);
	return 0;
}
