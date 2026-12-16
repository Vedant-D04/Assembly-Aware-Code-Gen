#include<cstdio>
using namespace std;
int n,m,a[100005],s[100005];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		s[i]=(s[i-1]+a[i])%m;
	}
	int ans=0;
	for(int i=0;i<=n;i++){
		ans+=s[i];
		if(ans>=m)ans-=m;
		ans+=n;
		ans-=i;
	}
	printf("%d\n",ans/2);
	return 0;
}
