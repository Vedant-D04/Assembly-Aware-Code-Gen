#include<cstdio>
using namespace std;
int n,k,a[105],f[257];
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	f[0]=1;
	for(int i=1;i<=n;i++)
		for(int j=256;j>=a[i];j--)f[j]=(f[j]+f[j-a[i]])%1000000007;
	printf("%d",f[k]);
	return 0;
}
