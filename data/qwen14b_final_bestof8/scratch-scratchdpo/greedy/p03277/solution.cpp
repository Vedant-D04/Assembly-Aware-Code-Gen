#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[100005],b[100005];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	int tot=0;
	for(int i=1;i<=n;i++){
		int t=0;
		for(int j=i;j<=n;j++){
			b[++t]=a[j];
			sort(b+1,b+t+1);
			a[tot+t]=b[(t+1)/2];
		}
		tot+=t;
	}
	sort(a+1,a+tot+1);
	printf("%d\n",a[(tot+1)/2]);
	return 0;
}
