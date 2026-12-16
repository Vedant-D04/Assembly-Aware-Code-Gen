#include<cstdio>
#include<algorithm>
using namespace std;
#define N 200005
int n,m,a[N],s[N];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)
		scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)
		a[i]=(a[i]+s[i-1])%m;
	int ans=0;
	for(int i=1;i<=n;i++){
		if(a[i]==i)
			ans++;
		else{
			int p=lower_bound(s+1,s+i,a[i]-i+m)%m)-s;
			if(p<i)
				ans++;
		}
		s[i]=a[i];
	}
	printf("%d",ans);
	return 0;
}
