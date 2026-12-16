#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
struct node{
	int mp,damage;
	bool all;
}a[105];
int n,m,t,b,ans=1<<30;
int f[105][100005];
bool cmp(int x,int y){
	return x>y;
}
void dp(){
	for (int i=1;i<=n;i++)
		for (int j=0;j<=t;j++)
			f[i][j]=f[i-1][j];
	for (int i=1;i<=n;i++)
		for (int j=0;j<=t;j++){
			if (j>=a[b].mp)
				f[i][j]=max(f[i][j],f[i-1][j-a[b].mp]+a[b].damage);
			if (a[b].all){
				if (j+a[b].mp>t)
					break;
				f[i][j+a[b].mp]=max(f[i][j+a[b].mp],f[i-1][j]+a[b].damage*i);
			}
		}
}
int main(){
	while(scanf("%d",&n),n){
		t=0;
		for (int i=1;i<=n;i++)
			scanf("%d",&a[i].damage),
			a[i].mp=0,a[i].all=false,
			t+=a[i].damage;
		scanf("%d",&m);
		for (int i=n+1;i<=n+m;i++)
			scanf("%*s%d%s%d",&a[i].mp,&t1,&a[i].damage),
			a[i].all=(t1[0]=='A');
		for (b=1;b<=n+m;b++)
			dp();
		ans=min(ans,f[n][t]);
	}
	printf("%d\n",ans);
	return 0;
}
