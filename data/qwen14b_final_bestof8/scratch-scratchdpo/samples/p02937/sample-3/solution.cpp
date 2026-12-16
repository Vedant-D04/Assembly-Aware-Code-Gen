#include<cstdio>
using namespace std;
int f[100005];
char s[100005],t[100005];
int main(){
	int n,m;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&s[i]);
	for(int i=1;i<=m;i++)scanf("%d",&t[i]);
	for(int i=1,j=0;i<=n&&j<m;i++){
		if(s[i]==t[j+1])f[++j]=i;
	}
	if(f[m]<=(long long)n*m){
		printf("%lld\n",f[m]*n/m);
	}else{
		int x=n-f[m]%n;
		if(f[m]%n==0)x+=n;
		int y=f[m]/n;
		if(x>n)printf("-1\n");
		else printf("%d\n",y*n+x);
	}
}
