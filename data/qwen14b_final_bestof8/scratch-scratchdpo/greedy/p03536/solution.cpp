#include<cstdio>
#include<algorithm>
using namespace std;
int n,h[5005],p[5005];
long long s;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d%d",h+i,p+i);
	sort(h+1,h+n+1);
	sort(p+1,p+n+1);
	int ans=0;
	for(int i=n;i>=1;i--){
		if(s<=h[i]){
			ans++;
			s+=p[i];
		}
	}
	printf("%d\n",ans);
	return 0;
}
