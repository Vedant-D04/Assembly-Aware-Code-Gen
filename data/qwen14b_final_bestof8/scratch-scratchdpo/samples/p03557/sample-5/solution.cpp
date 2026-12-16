#include<cstdio>
int n,x,y,z;
long long ans;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d%d%d",&x,&y,&z);
		if(x<y && y<z)
			ans++;
	}
	printf("%lld",ans);
	return 0;
}
