#include<cstdio>
#include<algorithm>
using namespace std;
int n,c,k,a[100001];
int main(){
	scanf("%d%d%d",&n,&c,&k);
	for(int i=0;i<n;i++)scanf("%d",&a[i]);
	sort(a,a+n);
	int ans=0;
	for(int i=0;i<n;i++){
		int st=a[i];
		int now=0;
		while(i<n&&a[i]<=st+k){
			now++;
			i++;
		}
		i--;
		ans+=((now-1)/c)+1;
	}
	printf("%d\n",ans);
	return 0;
}
