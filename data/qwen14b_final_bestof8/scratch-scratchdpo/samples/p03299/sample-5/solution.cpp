#include<cstdio>
#include<algorithm>
using namespace std;
const int N=105,inf=~0u>>2,P=1000000007;
int n,a[N],b[N];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]),b[i]=a[i];
	sort(b+1,b+n+1);
	for(int i=1;i<n;i++){
		if(a[i]==b[i])continue;
		int t=a[i]-b[i];
		int x=b[n];
		for(int j=n;j>=1;j--)if(b[j]!=x)b[j]=min(t,b[j]);
		t--;
		x=b[n];
		for(int j=n;j>=1;j--)if(b[j]!=x)b[j]=min(t,b[j]);
	}
	int ans=1;
	for(int i=1;i<n;i++)ans=ans*(1LL<<min(a[i],a[i+1])-1)%P;
	printf("%d\n",ans);
	return 0;
}
