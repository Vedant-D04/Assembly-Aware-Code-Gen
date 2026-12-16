#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,a[205][205],ans=0;
void solve(int x,int y,int s){
	if(x==n&&y==m){
		ans=max(ans,s);
		return;
	}
	if(x<n)solve(x+1,y,s+a[x+1][y]);
	if(y<m)solve(x,y+1,s+a[x][y+1]);
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			scanf("%d",&a[i][j]);
	solve(1,1,a[1][1]);
	printf("%d",ans);
	return 0;
}
