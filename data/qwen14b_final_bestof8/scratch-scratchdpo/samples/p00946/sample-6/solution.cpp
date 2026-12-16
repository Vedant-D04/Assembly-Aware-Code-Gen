#include<cstdio>
#include<algorithm>
#define MAXN 200010
int n,m,a[MAXN],b[MAXN];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) a[i]=i;
	while(m--){
		int x;
		scanf("%d",&x);
		int p=std::find(a+1,a+n+1,x)-a;
		std::rotate(a+p,a+p+1,a+n+1);
	}
	for(int i=1;i<=n;i++) printf("%d\n",a[i]);
	return 0;
}
