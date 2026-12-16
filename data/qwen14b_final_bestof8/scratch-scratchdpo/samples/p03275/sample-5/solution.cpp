#include <cstdio>
#include <algorithm>
using namespace std;
int N,a[100010],b[100010];
int main(){
	scanf("%d",&N);
	for(int i=1;i<=N;i++) scanf("%d",a+i);
	int tot=0;
	for(int i=1;i<=N;i++){
		int t=0;
		for(int j=i;j<=N;j++){
			b[++t]=a[j];
			nth_element(b+1,b+t+1,b+t+1);
			a[tot+=t&1]=b[(t>>1)+1];
		}
	}
	nth_element(a+1,a+tot+1,a+tot+1);
	printf("%d\n",a[(tot>>1)+1]);
	return 0;
}
