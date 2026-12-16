#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[100005],b[100005],c[100005],d[100005],t,tt,kk;
bool cmp(int x,int y){return x<y;}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	t=0;
	for(int i=1;i<=n;i++){
		tt=0;
		for(int j=i;j<=n;j++){
			b[++tt]=a[j];
			d[j]=tt;
		}
		sort(b+1,b+tt+1,cmp);
		kk=0;
		for(int j=i;j<=n;j++){
			c[++kk]=b[d[j]];
		}
		for(int j=1;j<=tt;j++)a[j]=c[j];
	}
	sort(a+1,a+n+1,cmp);
	printf("%d\n",a[(n+1)/2]);
	return 0;
}
