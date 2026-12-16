#include <cstdio>

int main() {
	int x;
	while(scanf("%d", &x) && x) {
		int i=0;
		for(;i*i*i<=x;i++);
		int j=0;
		for(;j*(j+1)*(j+2)/6<=x;j++);
		int ans=0;
		for(i--;i>=0;i--)
			for(j--;j>=0;j--)
				if(ans<i*i*i+j*(j+1)*(j+2)/6) ans=i*i*i+j*(j+1)*(j+2)/6;
		printf("%d\n", ans);
	}
	return 0;
}
