#include<cstdio>
#include<algorithm>
using namespace std;
int a[100005],b[100005];
int main(){
	int n,m=0,t;
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		b[++m]=a[i];
		for(int j=i-1;j>=1;j--){
			if(a[j]>a[j+1])swap(a[j],a[j+1]);
			b[++m]=a[j];
		}
	}
	nth_element(b+1,b+1+m/2,b+1+m);
	printf("%d",b[m/2+1]);
	return 0;
}
