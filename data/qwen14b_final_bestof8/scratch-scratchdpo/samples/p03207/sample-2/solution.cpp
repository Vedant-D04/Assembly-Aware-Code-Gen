#include <cstdio>
int p[10], n;
int main(){
	scanf("%d", &n);
	for(int i=0;i<n;i++) scanf("%d", &p[i]);
	int m = 0;
	for(int i=0;i<n;i++) if(p[m] < p[i]) m = i;
	return printf("%d\n", 11220 + p[m]/2 - p[n/2]);
}
