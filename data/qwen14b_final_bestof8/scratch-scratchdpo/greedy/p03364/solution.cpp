#include<cstdio>
int n,a[305][305],b[305][305];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			scanf(" %c",&a[i][j]);
	int ans=0;
	for(int i=0;i<n;i++)
		for(int j=0;j<n;j++){
			bool flag=true;
			for(int k=1;k<=n;k++)
				for(int l=1;l<=n;l++)
					if(a[k][l]!=a[(k+i)%n+1][(l+j)%n+1]||a[k][l]!=a[l][k])
						flag=false;
			if(flag) ans++;
		}
	printf("%d\n",ans);
	return 0;
}
