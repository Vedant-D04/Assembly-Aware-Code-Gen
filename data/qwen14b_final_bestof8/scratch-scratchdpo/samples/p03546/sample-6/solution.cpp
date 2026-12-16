#include <cstdio>
#define MAXN 201
#define INF 0x3f3f3f3f

int n,m,c[MAXN][10],a[MAXN][MAXN];

int main(){
	int i,j,k,t,ans=0;
	scanf("%d%d",&n,&m);
	for(i=0;i<=9;i++)
		for(j=0;j<=9;j++)
			scanf("%d",&c[i][j]);
	for(i=1;i<=n;i++)
		for(j=1;j<=m;j++){
			scanf("%d",&a[i][j]);
			if(a[i][j]!=-1){
				t=a[i][j];
				a[i][j]=INF;
				for(k=0;k<=9;k++)
					a[i][j]=min(a[i][j],c[t][k]+c[k][1]);
				ans+=a[i][j];
			}
		}
	printf("%d\n",ans);
	return 0;
}
