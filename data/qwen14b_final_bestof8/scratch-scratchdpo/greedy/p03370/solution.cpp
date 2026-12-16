#include<cstdio>
int n,x,m[105],s=0;
int main(){
	scanf("%d%d",&n,&x);
	for(int i=1;i<=n;i++){
		scanf("%d",&m[i]);
		s+=m[i];
	}
	x-=s;
	int ans=n;
	for(int i=1;i<=n;i++){
		ans+=(x/m[i]);
	}
	printf("%d",ans);
	return 0;
}
