#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=110,M=260,P=1e9+7;
int n,m,a[N],f[M];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	f[0]=1;
	for(int i=1;i<=n;i++)
		for(int j=m;j>=a[i];j--)
			f[j]=(f[j]+f[j^a[i]])%P;
	printf("%d\n",f[m]);
	return 0;
}
