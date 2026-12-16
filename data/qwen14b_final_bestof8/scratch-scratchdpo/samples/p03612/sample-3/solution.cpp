#include<cstdio>
int n,m,a[100005];
int main(){
	scanf("%d",&n);
	for (int i=1;i<=n;++i) scanf("%d",&a[i]);
	for (int i=n;i>=1;--i){
		if (a[i]==i) --m;
		else if (i==1||a[i]!=i-1) ++m;
	}
	printf("%d",m);
	return 0;
}
