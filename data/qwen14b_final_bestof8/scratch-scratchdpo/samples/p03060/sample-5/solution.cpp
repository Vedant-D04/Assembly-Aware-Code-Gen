#include<cstdio>
#include<algorithm>
using namespace std;
const int N=25;
int n;
int v[N],c[N];
int f[N];
int main(){
	scanf("%d",&n);
	for (int i=1;i<=n;i++) scanf("%d",v+i);
	for (int i=1;i<=n;i++) scanf("%d",c+i);
	for (int i=1;i<=n;i++)
		for (int j=50;j>=v[i];j--)
			f[j]=max(f[j],f[j-v[i]]+v[i]-c[i]);
	printf("%d\n",f[50]);
	return 0;
}
