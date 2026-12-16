#include<cstdio>
int n,m,a[105],b[105][105];
bool f;
void dfs(int x,int s){
	if(f)return;
	if(x==n+1){f=1;return;}
	for(int i=1;i<=m;i++)
		if(a[i]>=b[x][i]){
			a[i]-=b[x][i];
			dfs(x+1,s);
			a[i]+=b[x][i];
		}
}
int main(){
	while(scanf("%d%d",&n,&m),n+m){
		f=0;
		for(int i=1;i<=m;i++)scanf("%d",&a[i]);
		for(int i=1;i<=n;i++)
			for(int j=1;j<=m;j++)
				scanf("%d",&b[i][j]);
		dfs(1,0);
		if(f)puts("Yes");
		else puts("No");
	}
	return 0;
}
