#include<cstdio>
int n,m,x,y,d,a[100001];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++){
		scanf("%d%d%d",&x,&y,&d);
		a[y]-=d;
		a[x]+=d;
	}
	for(int i=1;i<=n;i++)a[i]+=a[i-1];
	for(int i=1;i<=n;i++)if(a[i])return printf("No"),0;
	return printf("Yes"),0;
}
