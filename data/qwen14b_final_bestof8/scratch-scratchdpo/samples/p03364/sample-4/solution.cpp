#include <stdio.h>
#define MAXN 300
char ch[MAXN+5][MAXN+5];
int main(){
	int n,i,j,k;
	scanf("%d",&n);
	for(i=1;i<=n;i++) scanf("%s",ch[i]+1);
	int ans=0;
	for(i=0;i<n;i++){
		for(j=0;j<n;j++){
			int flag=1;
			for(k=1;k<=n;k++){
				if(ch[k][(k+i)%n+1]!=ch[(k+j)%n+1][k]) {flag=0;break;}
			}
			if(flag) ans++;
		}
	}
	printf("%d\n",ans);
	return 0;
}
