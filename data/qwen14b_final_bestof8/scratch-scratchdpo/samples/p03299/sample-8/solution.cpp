#include<cstdio>
int n,h[101],f[101][5],p=1000000007;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&h[i]);
	f[0][0]=1;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=4;j++)f[i][j]=0;
		int mx=0;
		for(int j=0;j<=h[i];j++){
			if(j>=1&&j<=h[i-1])mx=(mx+f[i-1][j-1])%p;
			if(j>=2&&j<=h[i-1]+1)mx=(mx+f[i-1][j-2])%p;
			f[i][j]=mx;
		}
	}
	printf("%d\n",f[n][0]);
	return 0;
}
