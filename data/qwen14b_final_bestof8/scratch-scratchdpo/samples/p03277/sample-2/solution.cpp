#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 100005;
int n, a[MAXN];
long long ans;

namespace FWT {
	int f[MAXN], g[MAXN];
	
	void xorFWT(int *a, int len, int opt) {
		for(int step=1; step<len; step<<=1) {
			for(int i=0; i<len; i+=step<<1) {
				for(int j=0; j<step; j++) {
					int x=a[i+j], y=a[i+step+j];
					if(opt==1) {
						a[i+j]=x+y;
						a[i+step+j]=x-y;
					}
					else if(opt==-1) {
						a[i+j]=(x+y)/2;
						a[i+step+j]=(x-y)/2;
					}
				}
			}
		}
	}
	
	void andFWT(int *a, int len, int opt) {
		for(int step=1; step<len; step<<=1) {
			for(int i=0; i<len; i+=step<<1) {
				for(int j=0; j<step; j++) {
					int x=a[i+j], y=a[i+step+j];
					if(opt==1) {
						a[i+j]=x+y;
						a[i+step+j]=y;
					}
					else if(opt==-1) {
						a[i+j]=x-y;
						a[i+step+j]=y;
					}
				}
			}
		}
	}
	
	void orFWT(int *a, int len, int opt) {
		for(int step=1; step<len; step<<=1) {
			for(int i=0; i<len; i+=step<<1) {
				for(int j=0; j<step; j++) {
					int x=a[i+j], y=a[i+step+j];
					if(opt==1) {
						a[i+j]=x;
						a[i+step+j]=x+y;
					}
					else if(opt==-1) {
						a[i+j]=x-y;
						a[i+step+j]=y;
					}
				}
			}
		}
	}
	
	void cal(int *a, int len) {
		xorFWT(a, len, 1);
		andFWT(a, len, 1);
		orFWT(a, len, 1);
		
		for(int i=0; i<len; i++) a[i] = 1LL * a[i] * a[i] * a[i] % 998244353;
		
		orFWT(a, len, -1);
		andFWT(a, len, -1);
		xorFWT(a, len, -1);
	}
}

int main() {
	scanf("%d", &n);
	for(int i=1; i<=n; i++) scanf("%d", &a[i]);
	
	int lim=1;
	while(lim<=n) lim<<=1;
	
	for(int i=1; i<=n; i++) FWT::f[a[i]]++;
	
	FWT::cal(FWT::f, lim);
	
	for(int i=1; i<=n; i++) ans += FWT::f[a[i]];
	
	printf("%lld\n", ans/n);
	return 0;
}
