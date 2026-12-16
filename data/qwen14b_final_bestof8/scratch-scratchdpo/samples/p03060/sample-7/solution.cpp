#include<cstdio>
#include<algorithm>
using namespace std;
int n,v[21],c[21];
int f[201];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&v[i]);
	for(int i=1;i<=n;i++)scanf("%d",&c[i]);
	for(int i=1;i<=n;i++)
		for(int j=50;j>=c[i];j--)
			f[j]=max(f[j],f[j-c[i]]+v[i]-c[i]);
	printf("%d",f[50]);
	return 0;
}
