#include <cstdio>
int n,m,c[30];
main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++){
		int k;
		scanf("%d",&k);
		for(int j=0;j<k;j++){
			int t;
			scanf("%d",&t);
			c[t-1]++;
		}
	}
	int s=0;
	for(int i=0;i<m;i++)if(c[i]==n)s++;
	printf("%d",s);
}
