#include<cstdio>
using namespace std;
int n,k,ans=1,mod=998244353,a[305],b[305];
char s[305];
int main(){
	scanf("%s%d",s+1,&k);
	n=strlen(s+1);
	for(int i=1;i<=n;i++)a[i]=a[i-1]+(s[i]=='0');
	for(int i=1;i<=n;i++)b[i]=b[i-1]+(s[i]=='1');
	for(int i=1;i<=n;i++)
		ans=ans*(a[i]+b[n]-b[i])%mod;
	return printf("%d",ans),0;
}
