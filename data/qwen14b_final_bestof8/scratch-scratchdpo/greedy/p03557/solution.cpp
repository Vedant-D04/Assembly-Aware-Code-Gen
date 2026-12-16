#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[100005],b[100005],c[100005];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)scanf("%d",&b[i]);
	for(int i=1;i<=n;i++)scanf("%d",&c[i]);
	sort(a+1,a+n+1);
	sort(b+1,b+n+1);
	sort(c+1,c+n+1);
	int ans=0;
	for(int i=1,j=1,k=1;i<=n&&j<=n&&k<=n;){
		if(a[i]<b[j]&&b[j]<c[k]){
			ans+=n-k+1;
			i++;
		}
		else if(b[j]>=c[k])k++;
		else j++;
	}
	printf("%d\n",ans);
	return 0;
}
