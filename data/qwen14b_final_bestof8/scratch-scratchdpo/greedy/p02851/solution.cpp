#include<cstdio>
using namespace std;
int n,k,a[200005],s=0,t=0,ans=0;
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		s=(s+a[i])%k;
		t=(t+a[i]-i)%k;
		if(t<0)t+=k;
		ans+=a[t];
		a[t]++;
	}
	printf("%d",ans);
	return 0;
}
