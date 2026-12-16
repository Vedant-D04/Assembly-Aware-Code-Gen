#include<cstdio>
using namespace std;
int n,t,a[100005],f[100005];
int main(){
	scanf("%d%d",&n,&t);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	f[1]=1;
	for(int i=2;i<=n;i++){
		f[i]=0;
		for(int j=i-1;j>=1&&i-j<=t;j--)
			if(a[j]<=a[i])f[i]=(f[i]+f[j])%1000000007;
	}
	printf("%d\n",f[n]);
	return 0;
}
