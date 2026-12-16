#include<cstdio>
int n,m,a[100001],b[100001],c[100001];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++){
		scanf("%d%d%d",&a[i],&b[i],&c[i]);
	}
	int ans=1;
	for(int i=1;i<=m;i++){
		if(a[i]>b[i]){
			ans&=(c[i]>=0);
		}else{
			ans&=(c[i]<=0);
		}
	}
	if(ans){
		printf("Yes\n");
	}else{
		printf("No\n");
	}
	return 0;
}
