#include<cstdio>
int n,m,x,y,d,a[100001],b[100001];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++){
		scanf("%d%d%d",&x,&y,&d);
		if(x>y){
			a[x]=a[x]+d;
			b[y]=b[y]+d;
		}
		else{
			a[y]=a[y]-d;
			b[x]=b[x]-d;
		}
	}
	for(int i=1;i<=n;i++)
		if(a[i]!=b[i]){
			printf("No");
			return 0;
		}
	printf("Yes");
	return 0;
}
