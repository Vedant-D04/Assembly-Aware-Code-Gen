#include<cstdio>
using namespace std;
int a[55],n,cas=0;
bool check(int k){
	for(int i=1;i<=k;i++){
		int v=a[i];
		bool flag=false;
		for(int j=i+1;j<=k&&v+a[j]<=a[k+1];j++)
			if(check(k-j)&&v+a[j]>a[k+1]){
				flag=true;break;
			}
		if(!flag)return false;
	}
	return true;
}
int main(){
	while(scanf("%d",&n)&&n){
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		a[n+1]=100000;
		bool ok=true;
		for(int i=1;i<=n;i++){
			int l=1,r=i-1;
			while(l<r){
				int mid=(l+r)/2;
				if(a[mid]+a[i]<a[i+1])l=mid+1;else r=mid;
			}
			if(a[l]+a[i]>=a[i+1]){ok=false;break;}
		}
		if(!ok)printf("Case #%d: Cannot pay some amount\n",++cas);
		else if(!check(n))printf("Case #%d: Cannot use greedy algorithm\n",++cas);
		else printf("Case #%d: OK\n",++cas);
	}
}
