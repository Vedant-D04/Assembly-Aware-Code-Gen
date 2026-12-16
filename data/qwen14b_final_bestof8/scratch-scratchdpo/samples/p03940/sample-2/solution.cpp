#include<cstdio>
using namespace std;
int n,t,e,a[100005],ans=0;
int main(){
	scanf("%d%d%d",&n,&e,&t);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		ans+=a[i];
		if(i>1)ans+=max(0,a[i]-a[i-1]-t);
	}
	printf("%d",ans+e-a[n]);
	return 0;
}
