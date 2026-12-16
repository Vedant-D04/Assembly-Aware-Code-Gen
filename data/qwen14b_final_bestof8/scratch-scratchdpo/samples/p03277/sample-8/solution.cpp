#include<cstdio>
#include<algorithm>
using namespace std;
const int maxn=1e5+10;
int n,a[maxn];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++) scanf("%d",a+i);
	int sum=0;
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			sort(a+i,a+j+1);
			sum+=a[(j-i)/2+i];
		}
	}
	if(sum%(n*(n+1)/2)) printf("%d\n",sum/(n*(n+1)/2)+1);
	else printf("%d\n",sum/(n*(n+1)/2));
	return 0;
}
