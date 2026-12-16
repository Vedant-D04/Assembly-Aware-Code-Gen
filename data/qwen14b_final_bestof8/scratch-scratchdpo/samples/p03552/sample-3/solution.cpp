#include<cstdio>
#include<algorithm>
using namespace std;
int a[2005];
int main(){
	int n,z,w,i,j;
	scanf("%d%d%d",&n,&z,&w);
	for(i=1;i<=n;++i)scanf("%d",&a[i]);
	a[n+1]=0;
	int ans=abs(w-a[1]);
	for(i=1;i<=n;++i){
		for(j=i+1;j<=n;++j){
			int x=a[i],y=a[j];
			if((j-i)&1)x=abs(y-w),y=abs(x-z);
			else y=abs(y-z),x=abs(x-w);
			ans=max(ans,abs(x-y));
		}
	}
	printf("%d",ans);
	return 0;
}
