#include <cstdio>
using namespace std;

int n,m,a[101],b[101][101];
bool f;

void dfs(int x,int cnt)
{
	if(f)return;
	if(x==n){
		f=1;
		return;
	}
	for(int i=0;i<m;i++){
		if(a[i]>=b[x][i]){
			a[i]-=b[x][i];
			dfs(x+1,cnt+b[x][i]);
			a[i]+=b[x][i];
		}
	}
}

int main()
{
	while(1){
		scanf("%d%d",&n,&m);
		if(n==0 && m==0)break;
		for(int i=0;i<m;i++)scanf("%d",&a[i]);
		for(int i=0;i<n;i++)
			for(int j=0;j<m;j++)
				scanf("%d",&b[i][j]);
		f=0;
		dfs(0,0);
		if(f)puts("Yes");
		else puts("No");
	}
}
