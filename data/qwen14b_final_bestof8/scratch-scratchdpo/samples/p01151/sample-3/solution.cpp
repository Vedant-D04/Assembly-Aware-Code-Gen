#include<cstdio>
int n,a[55],b[55];
void dfs(int x,int tot){
	if(x==n+1){for(int i=1;i<=n;++i)printf("%d ",b[i]);puts("");exit(0);}
	for(int i=1;i<=n;++i)
		if(!a[i]&&(tot%a[i]==0||x==1)){
			a[i]=0;b[x]=i;dfs(x+1,tot+i);
		}
}
int main(){
	while(scanf("%d",&n)&&n){
		for(int i=1;i<=n;++i)scanf("%d",&a[i]);
		dfs(1,0);
		puts("No");
	}
	return 0;
}
