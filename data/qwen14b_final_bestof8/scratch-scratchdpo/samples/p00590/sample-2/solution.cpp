#include <stdio.h>
#include <string.h>

int main()
{
	int n=0, p=0, k=0, t=0;
	int num[10001];

	while(scanf("%d", &n)!=EOF){
		t++;
		memset(num, 0, sizeof(num));
		k = 0;
		for(int i=2; i<=n; i++){
			num[i] = 1;
		}
		for(int i=2; i*i<=n; i++){
			if(num[i]){
				for(int j=i*i; j<=n; j+=i){
					num[j]=0;
				}
			}
		}
		p=0;
		for(int i=2; i<=n/2; i++){
			if(num[i] && num[n-i+1]){
				p++;
			}
		}
		printf("Case %d: %d\n", t, p);
	}

	return 0;
}
